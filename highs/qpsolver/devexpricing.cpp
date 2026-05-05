/* * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * */
/*                                                                       */
/*    This file is part of the HiGHS linear optimization suite           */
/*                                                                       */
/*    Available as open-source under the MIT License                     */
/*                                                                       */
/* * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * */
#include "devexpricing.hpp"
#include "qpsolver/basis.hpp"
#include "qpsolver/reducedcosts.hpp"
#include "qpsolver/runtime.hpp"

HighsInt DevexPricing::chooseconstrainttodrop(const QpVector& lambda) {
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

    double val = lambda.value[indexinbasis] * lambda.value[indexinbasis] /
                 weights[indexinbasis];
    if (val > maxabslambda && fabs(lambda.value[indexinbasis]) >
                                  runtime.settings.lambda_zero_threshold) {
      if (basis.getstatus(active_constraint_index[i]) ==
              BasisStatus::kActiveAtLower &&
          -lambda.value[indexinbasis] > 0) {
        minidx = active_constraint_index[i];
        maxabslambda = val;
      } else if (basis.getstatus(active_constraint_index[i]) ==
                     BasisStatus::kActiveAtUpper &&
                 lambda.value[indexinbasis] > 0) {
        minidx = active_constraint_index[i];
        maxabslambda = val;
      } else {
        // TODO
      }
    }
  }

  return minidx;
}

DevexPricing::DevexPricing(Runtime& rt, Basis& bas, ReducedCosts& rc)
    : runtime(rt),
      basis(bas),
      redcosts(rc),
      // clang-format off
      weights(std::vector<double>(rt.instance.num_var, 1.0)) {};
// clang-format on

// B lambda = g
// lambda = inv(B)g
// lambda = Z'g == reduced gradient ??
// no: lambda = Y'g !!
// dual values updated as:
// c_N^T  += alpha_D * a_p^T (pivotal row)
// alpha_D = -c_q / a_pq
HighsInt DevexPricing::price(const QpVector& x, const QpVector& gradient) {
  QpVector& lambda = redcosts.getReducedCosts();
  HighsInt minidx = chooseconstrainttodrop(lambda);
  return minidx;
}

void DevexPricing::recompute() {
  // do nothing
}

void DevexPricing::update_weights(const QpVector& aq, const QpVector& ep, HighsInt p,
                    HighsInt q) {
  HighsInt rowindex_p = basis.getindexinfactor()[p];
  double weight_p = weights[rowindex_p];
  for (HighsInt i = 0; i < runtime.instance.num_var; i++) {
    if (i == rowindex_p) {
      weights[i] = weight_p / (aq.value[rowindex_p] * aq.value[rowindex_p]);
    } else {
      weights[i] += (aq.value[i] * aq.value[i]) /
                    (aq.value[rowindex_p] * aq.value[rowindex_p]) * weight_p *
                    weight_p;
    }
    if (weights[i] > 1e7) {
      weights[i] = 1.0;
    }
  }
}