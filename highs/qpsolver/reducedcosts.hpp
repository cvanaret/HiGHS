/* * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * */
/*                                                                       */
/*    This file is part of the HiGHS linear optimization suite           */
/*                                                                       */
/*    Available as open-source under the MIT License                     */
/*                                                                       */
/* * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * */
#ifndef __SRC_LIB_REDUCEDCOSTS_HPP__
#define __SRC_LIB_REDUCEDCOSTS_HPP__

#include "qpsolver/qpvector.hpp"

class Basis;
class Gradient;
struct Runtime;

class ReducedCosts {
  Basis& basis;

  Gradient& gradient;

  QpVector reducedcosts;
  bool uptodate;

 public:
  ReducedCosts(Runtime& rt, Basis& bas, Gradient& grad);

  void recompute();

  QpVector& getReducedCosts();

  void update();
};

#endif
