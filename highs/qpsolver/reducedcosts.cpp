/* * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * */
/*                                                                       */
/*    This file is part of the HiGHS linear optimization suite           */
/*                                                                       */
/*    Available as open-source under the MIT License                     */
/*                                                                       */
/* * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * */
#include "qpsolver/reducedcosts.hpp"

#include "qpsolver/basis.hpp"
#include "qpsolver/gradient.hpp"
#include "qpsolver/runtime.hpp"

ReducedCosts::ReducedCosts(Runtime& rt, Basis& bas, Gradient& grad)
    : basis(bas),
      gradient(grad),
      reducedcosts(QpVector(rt.instance.num_var)),
      uptodate(false) {}

void ReducedCosts::recompute() {
  basis.ftran(gradient.getGradient(), reducedcosts);
  uptodate = true;
}

QpVector& ReducedCosts::getReducedCosts() {
  if (!uptodate) {
    recompute();
  }
  return reducedcosts;
}

void ReducedCosts::update() { uptodate = false; }