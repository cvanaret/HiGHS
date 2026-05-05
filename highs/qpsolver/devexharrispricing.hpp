/* * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * */
/*                                                                       */
/*    This file is part of the HiGHS linear optimization suite           */
/*                                                                       */
/*    Available as open-source under the MIT License                     */
/*                                                                       */
/* * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * */
#ifndef __SRC_LIB_PRICING_DEVEXHARRISPRICING_HPP__
#define __SRC_LIB_PRICING_DEVEXHARRISPRICING_HPP__

#include <vector>
#include "pricing.hpp"

class Basis;
class ReducedCosts;
struct Runtime;

// 44839, 78965849.088174, 559, 138.681866, 0.000671, 7998

class DevexHarrisPricing : public Pricing {
 private:
  Runtime& runtime;
  Basis& basis;
  ReducedCosts& redcosts;
  std::vector<double> weights;

  HighsInt chooseconstrainttodrop(const QpVector& lambda);

 public:
  DevexHarrisPricing(Runtime& rt, Basis& bas, ReducedCosts& rc);

  HighsInt price(const QpVector& x, const QpVector& gradient) override;

  void recompute() override;

  void update_weights(const QpVector& aq, const QpVector& ep, HighsInt p,
                      HighsInt q) override;
};

#endif
