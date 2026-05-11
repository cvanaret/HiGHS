/* * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * */
/*                                                                       */
/*    This file is part of the HiGHS linear optimization suite           */
/*                                                                       */
/*    Available as open-source under the MIT License                     */
/*                                                                       */
/* * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * */
#ifndef __SRC_LIB_PRICING_STEEPESTEDGEPRICING_HPP__
#define __SRC_LIB_PRICING_STEEPESTEDGEPRICING_HPP__

#include "qpsolver/pricing.hpp"
#include <vector>

class Basis;
class ReducedCosts;
struct Runtime;

class SteepestEdgePricing : public Pricing {
 private:
  Runtime& runtime;
  Basis& basis;
  ReducedCosts& redcosts;
  std::vector<double> weights;

  HighsInt chooseconstrainttodrop(const QpVector& lambda);

 public:
  SteepestEdgePricing(Runtime& rt, Basis& bas, ReducedCosts& rc);

  HighsInt price(const QpVector& x, const QpVector& gradient) override;

  double compute_exact_weight(HighsInt i);

  void compute_exact_weights();

  bool check_weight(HighsInt i);

  bool check_weights();

  void recompute() override;

  void update_weights(const QpVector& aq, const QpVector& ep, HighsInt p,
                      HighsInt q) override;
};

#endif