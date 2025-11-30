

#include <float.h>
#include <iostream>
#include <rl/plan/Sampler.h>
#include <rl/plan/SimpleModel.h>
#include <rl/plan/Verifier.h>
#include <rl/plan/Viewer.h>
#include <boost/make_shared.hpp>
#include "YourPlanner.h"
YourPlanner::YourPlanner() :
  RrtConConBase()
{
}

YourPlanner::~YourPlanner()
{
}

::std::string
YourPlanner::getName() const
{
  return "Your Planner";
}

 KdTree::KdTree(Vertex root)
  {
    this->kd = 6;
    this->root = KdTree::newNode(root);
  }
  KdTree::~KdTree()=default;

  KdTree::Node *KdTree::insertRec(const Tree& tree,
    Node* root,
    Vertex point,
    unsigned depth)
  {
    // Tree is empty?
    if (root == nullptr)
      return KdTree::newNode(point);

    // Calculate current dimension  of comparison
    unsigned dim = depth % kd;

    // Compare the new point with root on current dimension
    // and decide the left or right subtree

    if ((*tree[point].q)[dim] < ((*tree[root->point].q)[dim]))
      root->left  = insertRec(tree, root->left, point, depth + 1);
    else
      root->right = insertRec(tree, root->right, point, depth + 1);

    return root;
  }
  // Inserts a new node and returns root of modified tree
  // The parameter depth is used to decide axis of comparison
  KdTree::Node* KdTree::insert(const Tree &tree, Node *root, Vertex point)
  {
    return KdTree::insertRec(tree, root, point, 0);

  }


  // NN Search using priority queue

KdTree::Node* KdTree::nnSearch(const Tree &tree,
    ::rl::plan::SimpleModel *model,
    KdTree::Node* node,
    ::rl::math::Vector& query,
    int depth,
    double& bestDist,
    KdTree::Node*& bestNode)
{
    if (node == nullptr) return bestNode;  // At leaf: return best found so far
    if (node->point==nullptr)
      return bestNode;
    float dist = model->transformedDistance((*tree[node->point].q), query);
    int dim = depth % kd;

    if (dist < bestDist) {  // Update best node
      bestNode = node;
      bestDist = dist;
    }

    // Choose which branch to search first
    Node* nextBranch = (query[dim] < (*tree[node->point].q)[dim]) ? node->left : node->right;
    Node* otherBranch = (nextBranch == node->left) ? node->right : node->left;

    // Search first branch
    bestNode = nnSearch(tree, model, nextBranch, query, depth + 1, bestDist, bestNode);

    // Check if the other branch should be searched
    if (abs(query[dim] - (*tree[node->point].q)[dim]) < model->inverseOfTransformedDistance(bestDist)) {
      bestNode = nnSearch(tree, model, otherBranch, query, depth + 1, bestDist, bestNode);
    }
    return bestNode;
  }

// Nearest neighbor search function
RrtConConBase::Neighbor YourPlanner::nearest(Tree &tree, KdTree &kdTree, rl::math::Vector &chosen) {
    double bestDist = FLT_MAX;
    KdTree::Node* bestNode = nullptr;

    // Perform nearest neighbor search
    bestNode = kdTree.nnSearch(tree, this->model, kdTree.root, chosen, 0, bestDist, bestNode);

    // Ensure we found a valid nearest neighbor
    if (!bestNode) {
      throw std::runtime_error("No nearest neighbor found.");
    }

    // Return a valid address pointing to an existing node
    Neighbor p(bestNode->point, model->inverseOfTransformedDistance(bestDist));

    return p;
  }

void
YourPlanner::choose(::rl::math::Vector& chosen)
{
  //your modifications here
  RrtConConBase::choose(chosen);
}

RrtConConBase::Vertex 
YourPlanner::connect(Tree& tree, const Neighbor& nearest, const ::rl::math::Vector& chosen)
{
  //your modifications here
  return RrtConConBase::connect(tree, nearest, chosen);
}

RrtConConBase::Vertex 
YourPlanner::extend(Tree& tree, const Neighbor& nearest, const ::rl::math::Vector& chosen)
{
  //your modifications here
  return RrtConConBase::extend(tree, nearest, chosen);
}

bool
YourPlanner::solve()
{
  this->time = ::std::chrono::steady_clock::now();
  // Define the roots of both trees
  this->begin[0] = this->addVertex(this->tree[0], ::std::make_shared< ::rl::math::Vector >(*this->start));
  this->begin[1] = this->addVertex(this->tree[1], ::std::make_shared< ::rl::math::Vector >(*this->goal));

  Tree* a = &this->tree[0];
  Tree* b = &this->tree[1];
  //add vertex to kdtree
    KdTree* kda = new KdTree(this->begin[0]);
    KdTree* kdb = new KdTree(this->begin[1]);


  ::rl::math::Vector chosen(this->model->getDof());
  while ((::std::chrono::steady_clock::now() - this->time) < this->duration)
  {
    //First grow tree a and then try to connect b.
    //then swap roles: first grow tree b and connect to a.
    for (::std::size_t j = 0; j < 2; ++j)
    {
      //Sample a random configuration
      this->choose(chosen);

      //Find the nearest neighbour in the tree
      Neighbor aNearest = this->nearest(*a, *kda, chosen);
      //Neighbor aNearest = this->RrtConConBase::nearest(*a, chosen);
      //TODO remove for testing
      /**
      Neighbor aNearestTest = this->RrtConConBase::nearest(*a, chosen);

      if (!this->areEqual(*(*a)[aNearest.first].q, *(*a)[aNearestTest.first].q)) {
        aNearest = aNearestTest;
      }
      **/
      //Do a CONNECT step from the nearest neighbour to the sample
      Vertex aConnected = this->connect(*a, aNearest, chosen);
      //If a new node was inserted tree a
      if (NULL != aConnected)
      {
        //add new node to kdtree
        kda->insert(*a, kda->root, aConnected);

        Neighbor bNearest = this->nearest(*b, *kdb, *(*a)[aConnected].q);
        //Neighbor bNearest = this->RrtConConBase::nearest(*b, *(*a)[aConnected].q);
        //todo remove for testing
        /**
        Neighbor bNearestTest = this->RrtConConBase::nearest(*b, *(*a)[aConnected].q);
        if (!this->areEqual(*(*b)[bNearest.first].q, *(*b)[bNearestTest.first].q)) {
          bNearest = bNearestTest;
        }
        **/
        Vertex bConnected = this->connect(*b, bNearest, *(*a)[aConnected].q);

        if (NULL != bConnected)
        {
          //Test if we could connect both trees with each other
          kdb->insert(*b, kdb->root, bConnected);
          if (this->areEqual(*(*a)[aConnected].q, *(*b)[bConnected].q))
          {
            this->end[0] = &this->tree[0] == a ? aConnected : bConnected;
            this->end[1] = &this->tree[1] == b ? bConnected : aConnected;
            return true;
          }
        }
      }
      //Swap the roles of a and b

      using ::std::swap;
      swap(kda, kdb);
      swap(a, b);
    }

  }
  return false;
}

