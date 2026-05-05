/* * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * */
/*                                                                       */
/*    This file is part of the HiGHS linear optimization suite           */
/*                                                                       */
/*    Available as open-source under the MIT License                     */
/*                                                                       */
/* * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * */
#include "gradient.hpp"
#include "runtime.hpp"

Gradient::Gradient(Runtime& rt)
    : runtime(rt), gradient(QpVector(rt.instance.num_var)), uptodate(false) {}

void Gradient::recompute() {
  runtime.instance.Q.vec_mat(runtime.primal, gradient);
  gradient += runtime.instance.c;
  uptodate = true;
  numupdates = 0;
}

QpVector& Gradient::getGradient() {
  if (!uptodate ||
      numupdates >= runtime.settings.gradientrecomputefrequency) {
    recompute();
  }
  return gradient;
}

void Gradient::update(QpVector& buffer_Qp, double stepsize) {
  gradient.saxpy(stepsize, buffer_Qp);
  numupdates++;
}