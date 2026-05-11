/* * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * */
/*                                                                       */
/*    This file is part of the HiGHS linear optimization suite           */
/*                                                                       */
/*    Available as open-source under the MIT License                     */
/*                                                                       */
/* * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * */
#ifndef __SRC_LIB_PRICING_DANTZIGPRICING_HPP__
#define __SRC_LIB_PRICING_DANTZIGPRICING_HPP__

#include "pricing.hpp"

class Basis;
class ReducedCosts;
struct Runtime;

// 51561, 78965838.346823, 559, 213.280772, 0.000812, 801

class DantzigPricing : public Pricing {
 private:
  Runtime& runtime;
  Basis& basis;
  ReducedCosts& redcosts;

  HighsInt chooseconstrainttodrop(const QpVector& lambda);

 public:
  DantzigPricing(Runtime& rt, Basis& bas, ReducedCosts& rc);

  HighsInt price(const QpVector& x, const QpVector& gradient) override;

  void recompute() override;

  void update_weights(const QpVector& aq, const QpVector& ep, HighsInt p,
                      HighsInt q) override;
};

#endif
