/* * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * */
/*                                                                       */
/*    This file is part of the HiGHS linear optimization suite           */
/*                                                                       */
/*    Available as open-source under the MIT License                     */
/*                                                                       */
/* * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * */
#ifndef __SRC_LIB_NEWFACTOR_HPP__
#define __SRC_LIB_NEWFACTOR_HPP__

#include <string>
#include <vector>
#include "HighsInt.h"
#include "qpsolver/qpconst.hpp"

class Basis;
struct QpVector;
struct Runtime;

class CholeskyFactor {
 private:
  bool uptodate = false;
  HighsInt numberofreduces = 0;

  Runtime& runtime;

  Basis& basis;

  HighsInt current_k = 0;
  HighsInt current_k_max;
  std::vector<double> L;

  bool has_negative_eigenvalue = false;
  std::vector<double> a;

  void resize(HighsInt new_k_max);

 public:
  CholeskyFactor(Runtime& rt, Basis& bas);

  void recompute();

  QpSolverStatus expand(const QpVector& yp, QpVector& gyp, QpVector& l,
                        QpVector& m);

  void solveL(QpVector& rhs);

  // solve L' u = v
  void solveLT(QpVector& rhs);

  void solve(QpVector& rhs);

  void eliminate(std::vector<double>& m, HighsInt i, HighsInt j, HighsInt kmax,
                 HighsInt currentk);

  void reduce(const QpVector& buffer_d, const HighsInt maxabsd, bool p_in_v);

  void report(std::string name = "");

  double density();
};

#endif
