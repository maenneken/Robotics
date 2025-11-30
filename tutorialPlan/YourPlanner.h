#ifndef _YOUR_PLANNER_H_
#define _YOUR_PLANNER_H_

#ifndef M_PI
#define M_PI           3.14159265358979323846
#include <rl/plan/SimpleModel.h>
#endif

#include "RrtConConBase.h"

using namespace ::rl::plan;

/**
*	The implementation of your planner.
*	modify any of the existing methods to improve planning performance.
*/

//KD tree based on https://www.geeksforgeeks.org/search-and-insertion-in-k-dimensional-tree/
class KdTree : public RrtConConBase{
public:
  struct Node {

    Vertex point;
    Node *left, *right;
  };
  Node *newNode(Vertex pos)
  {
    //remove for faster time
    //vertices.push_back(pos);
    Node *temp = new Node;
    temp->point = pos;
    temp->left = temp->right = NULL;
    return temp;
  }

  unsigned long kd;
  Node *root;
  std::vector<void*> vertices;

  virtual ~KdTree();

  explicit KdTree(Vertex root);
  Node *insertRec(const Tree &tree, Node *root, Vertex point, unsigned depth);
  // Inserts a new node and returns root of modified tree
  // The parameter depth is used to decide axis of comparison
  Node* insert(const Tree &tree,Node *root, Vertex point);
  // NN Search using priority queue
  Node* nnSearch(const Tree &tree,
    ::rl::plan::SimpleModel *model,
    Node* node,
    ::rl::math::Vector& query,
    int depth,
    double& bestDist,  // Pass by reference to track updates
    Node*& bestNode  // Store the best node instead of just the point
);
};


class YourPlanner : public RrtConConBase
{
public:
  YourPlanner();

  virtual ~YourPlanner();

  virtual ::std::string getName() const;

  bool solve();

protected:
  void choose(::rl::math::Vector& chosen);

  RrtConConBase::Vertex connect(Tree& tree, const Neighbor& nearest, const ::rl::math::Vector& chosen);

  RrtConConBase::Vertex extend(Tree& tree, const Neighbor& nearest, const ::rl::math::Vector& chosen);

  RrtConConBase::Neighbor nearest(Tree &tree, KdTree &kdTree, rl::math::Vector &chosen);
private:

};


#endif // _YOUR_PLANNER_H_
