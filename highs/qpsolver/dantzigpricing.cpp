/* * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * */
/*                                                                       */
/*    This file is part of the HiGHS linear optimization suite           */
/*                                                                       */
/*    Available as open-source under the MIT License                     */
/*                                                                       */
/* * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * */
#include "dantzigpricing.hpp"
#include "basis.hpp"
#include "reducedcosts.hpp"
#include "runtime.hpp"

HighsInt DantzigPricing::chooseconstrainttodrop(const QpVector& lambda) {
  auto active_constraint_index = basis.getactive();
  auto constraintindexinbasisfactor = basis.getindexinfactor();

  HighsInt minidx = -1;
  double maxabslambda = 0.0;
  for (size_t i = 0; i < active_constraint_index.size(); i++) {
    HighsInt indexinbasis =
        constraintindexinbasisfactor[active_constraint_index[i]];
    if (indexinbasis == -1) {
      printf("error\n");
    }
    assert(indexinbasis != -1);

    if (basis.getstatus(active_constraint_index[i]) ==
            BasisStatus::kActiveAtLower &&
        -lambda.value[indexinbasis] > maxabslambda) {
      minidx = active_constraint_index[i];
      maxabslambda = -lambda.value[indexinbasis];
    } else if (basis.getstatus(active_constraint_index[i]) ==
                   BasisStatus::kActiveAtUpper &&
               lambda.value[indexinbasis] > maxabslambda) {
      minidx = active_constraint_index[i];
      maxabslambda = lambda.value[indexinbasis];
    } else {
      // TODO
    }
  }

  if (maxabslambda <= runtime.settings.lambda_zero_threshold) {
    // printf("maxabslambda %lf\n", log(maxabslambda));
    return -1;
  }
  return minidx;
}

DantzigPricing::DantzigPricing(Runtime& rt, Basis& bas, ReducedCosts& rc)
    // clang-format off
    : runtime(rt), basis(bas), redcosts(rc) {};

// clang-format on
HighsInt DantzigPricing::price(const QpVector& x, const QpVector& gradient) {
  HighsInt minidx = chooseconstrainttodrop(redcosts.getReducedCosts());
  return minidx;
}

void DantzigPricing::recompute() {
  // do nothing
}

void DantzigPricing::update_weights(const QpVector& aq, const QpVector& ep, HighsInt p,
                    HighsInt q) {
  // does nothing
}