/* * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * */
/*                                                                       */
/*    This file is part of the HiGHS linear optimization suite           */
/*                                                                       */
/*    Available as open-source under the MIT License                     */
/*                                                                       */
/* * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * */
#ifndef __SRC_LIB_FEASIBILITYBOUNDED_HPP__
#define __SRC_LIB_FEASIBILITYBOUNDED_HPP__

#include "qpconst.hpp"

class HighsTimer;
struct Instance;
struct QpHotstartInformation;
struct Settings;
struct Statistics;

void computeStartingPointBounded(Instance& instance, Settings& settings,
                                Statistics& stats,
                                QpModelStatus& modelstatus,
                                QpHotstartInformation& result,
                                HighsTimer& timer);
#endif