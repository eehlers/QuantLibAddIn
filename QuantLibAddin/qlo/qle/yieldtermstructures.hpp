/* -*- mode: c++; tab-width: 4; indent-tabs-mode: nil; c-basic-offset: 4 -*- */

/*
 Copyright (C) 2026

 This file is part of QuantLib, a free-software/open-source library
 for financial quantitative analysts and developers - https://www.quantlib.org/

 QuantLib is free software: you can redistribute it and/or modify it
 under the terms of the QuantLib license.  You should have received a
 copy of the license along with this program; if not, please email
 <quantlib-dev@lists.sf.net>. The license is also available online at
 <https://www.quantlib.org/license.shtml>.

 This program is distributed in the hope that it will be useful, but WITHOUT
 ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS
 FOR A PARTICULAR PURPOSE.  See the license for more details.
*/

#ifndef qla_qle_yieldtermstructures_hpp
#define qla_qle_yieldtermstructures_hpp

#include <qlo/termstructures.hpp>

#include <ql/handle.hpp>
#include <ql/quote.hpp>
#include <ql/time/date.hpp>
#include <ql/time/calendar.hpp>
#include <ql/time/daycounter.hpp>
#include <ql/termstructures/yieldtermstructure.hpp>
#include <ql/termstructures/defaulttermstructure.hpp>
#include <ql/indexes/iborindex.hpp>

#include <string>
#include <vector>

namespace QuantLibAddin {

		class QleDiscountRatioModifiedCurve : public YieldTermStructure {
			public:
				QleDiscountRatioModifiedCurve(
						const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
						const QuantLib::Handle<QuantLib::YieldTermStructure>& baseCurve,
						const QuantLib::Handle<QuantLib::YieldTermStructure>& numCurve,
						const QuantLib::Handle<QuantLib::YieldTermStructure>& denCurve,
						bool permanent);
		};

		class QleInterpolatedDiscountCurve : public YieldTermStructure {
			public:
				QleInterpolatedDiscountCurve(
						const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
						const std::vector<QuantLib::Date>& dates,
						const std::vector<QuantLib::Handle<QuantLib::Quote> >& quotes,
						QuantLib::Natural settlementDays,
						const QuantLib::Calendar& calendar,
						const QuantLib::DayCounter& dayCounter,
						const std::string& interpolation,
						const std::string& extrapolation,
						bool permanent);
		};

		class QleInterpolatedDiscountCurve2 : public YieldTermStructure {
			public:
				QleInterpolatedDiscountCurve2(
						const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
						const std::vector<QuantLib::Date>& dates,
						const std::vector<QuantLib::Handle<QuantLib::Quote> >& quotes,
						const QuantLib::DayCounter& dayCounter,
						const std::string& interpolation,
						const std::string& extrapolation,
						bool permanent);
		};

		class QleSpreadedDiscountCurve : public YieldTermStructure {
			public:
				QleSpreadedDiscountCurve(
						const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
						const QuantLib::Handle<QuantLib::YieldTermStructure>& referenceCurve,
						const std::vector<QuantLib::Date>& dates,
						const std::vector<QuantLib::Handle<QuantLib::Quote> >& quotes,
						const std::string& interpolation,
						const std::string& extrapolation,
						bool permanent);
		};

		class QleWeightedYieldTermStructure : public YieldTermStructure {
			public:
				QleWeightedYieldTermStructure(
						const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
						const QuantLib::Handle<QuantLib::YieldTermStructure>& yts1,
						const QuantLib::Handle<QuantLib::YieldTermStructure>& yts2,
						QuantLib::Real w1,
						QuantLib::Real w2,
						bool permanent);
		};

		class QleBondYieldShiftedCurveSpread : public YieldTermStructure {
			public:
				QleBondYieldShiftedCurveSpread(
						const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
						const QuantLib::Handle<QuantLib::YieldTermStructure>& originalCurve,
						QuantLib::Real bondSpread, QuantLib::Real duration, bool permanent);
		};

		class QleBondYieldShiftedCurve : public YieldTermStructure {
			public:
				QleBondYieldShiftedCurve(
						const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
						const QuantLib::Handle<QuantLib::YieldTermStructure>& originalCurve,
						const std::vector<QuantLib::Real>& bondYields,
						const std::vector<QuantLib::Real>& bondDurations,
						bool permanent);
		};

		class QleEffectiveBondDiscountCurve : public YieldTermStructure {
			public:
				QleEffectiveBondDiscountCurve(
						const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
						const QuantLib::Handle<QuantLib::YieldTermStructure>& reference,
						const QuantLib::Handle<QuantLib::DefaultProbabilityTermStructure>& credit,
						const QuantLib::Handle<QuantLib::Quote>& securitySpread,
						const QuantLib::Handle<QuantLib::Quote>& recoveryRate,
						bool permanent);
		};

		class QleSpreadedIndexYieldCurve : public YieldTermStructure {
			public:
				QleSpreadedIndexYieldCurve(
						const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
						const boost::shared_ptr<QuantLib::IborIndex>& originalIndex,
						const boost::shared_ptr<QuantLib::IborIndex>& referenceIndex,
						QuantLib::Real spread,
						bool spreadOnReference,
						bool permanent);
		};

		class QleIborFallbackCurve : public YieldTermStructure {
			public:
				QleIborFallbackCurve(
						const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
						const boost::shared_ptr<QuantLib::IborIndex>& originalIndex,
						const boost::shared_ptr<QuantLib::OvernightIndex>& rfrIndex,
						QuantLib::Real spread,
						const QuantLib::Date& switchDate,
						bool permanent);
		};

		class QleImpliedTermStructureTime : public YieldTermStructure {
			public:
				QleImpliedTermStructureTime(const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
						const QuantLib::Handle<QuantLib::YieldTermStructure>& curve, QuantLib::Real referenceTime, bool permanent);
		};

		class QleImpliedTermStructure : public YieldTermStructure {
			public:
				QleImpliedTermStructure(
						const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
						const QuantLib::Handle<QuantLib::YieldTermStructure>& curve,
						const QuantLib::Date& referenceDate,
						bool permanent);
		};

		class QleFlatForwardDividendCurve : public YieldTermStructure {
			public:
				QleFlatForwardDividendCurve(
						const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
						const QuantLib::Date& asof,
						const QuantLib::Handle<QuantLib::YieldTermStructure>& dividendCurve,
						const QuantLib::Handle<QuantLib::YieldTermStructure>& forecastCurve,
						bool permanent);
		};

		std::vector<QuantLib::Real> qleEquityAnnouncedDividends(
				const QuantLib::Date& referenceDate,
				const std::vector<QuantLib::Date>& exDates,
				const std::vector<QuantLib::Date>& payDates,
				const std::vector<QuantLib::Real>& amounts,
				const QuantLib::Handle<QuantLib::YieldTermStructure>& discountCurve,
				const QuantLib::DayCounter& dayCounter,
				const std::vector<QuantLib::Date>& dates);

		class QleYieldPlusDefaultCurve : public YieldTermStructure {
			public:
				QleYieldPlusDefaultCurve(const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
						const QuantLib::Handle<QuantLib::YieldTermStructure>& yts,
						const std::vector<QuantLib::Handle<QuantLib::DefaultProbabilityTermStructure> >& df,
						const std::vector<QuantLib::Handle<QuantLib::Quote> >& rr, const std::vector<QuantLib::Real>& weights, bool permanent);
		};

}

#endif
