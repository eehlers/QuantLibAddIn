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

#ifndef qla_qle_inflation_hpp
#define qla_qle_inflation_hpp

#include <qlo/termstructures.hpp>

#include <ql/handle.hpp>
#include <ql/termstructures/volatility/volatilitytype.hpp>
#include <ql/quote.hpp>
#include <ql/index.hpp>
#include <ql/math/matrix.hpp>
#include <ql/time/date.hpp>
#include <ql/time/period.hpp>
#include <ql/time/calendar.hpp>
#include <ql/time/daycounter.hpp>
#include <ql/time/frequency.hpp>
#include <ql/time/businessdayconvention.hpp>
#include <ql/termstructures/inflationtermstructure.hpp>
#include <ql/termstructures/yieldtermstructure.hpp>
#include <ql/termstructures/volatility/inflation/cpivolatilitystructure.hpp>
#include <ql/termstructures/volatility/inflation/yoyinflationoptionletvolatilitystructure.hpp>

#include <string>
#include <vector>
#include <qle/termstructures/dynamicstype.hpp>
#include <qle/termstructures/strippedcpivolatilitystructure.hpp>

namespace QuantLibAddin {

		OH_OBJ_CLASS(ZeroInflationTermStructure, InflationTermStructure);
		OH_OBJ_CLASS(YoYInflationTermStructure, InflationTermStructure);
		OH_OBJ_CLASS(CPIVolatilitySurface, VolatilityTermStructure);
		OH_OBJ_CLASS(YoYOptionletVolatilitySurface, VolatilityTermStructure);

		typedef QuantLib::Handle<QuantLib::ZeroInflationTermStructure> QleZeroInflHandle;
		typedef QuantLib::Handle<QuantLib::YoYInflationTermStructure> QleYoYInflHandle;
		typedef QuantLib::Handle<QuantLib::CPIVolatilitySurface> QleCPIVolHandle;
		typedef QuantLib::Handle<QuantLib::YoYOptionletVolatilitySurface> QleYoYVolHandle;
		typedef QuantLib::Handle<QuantLib::Quote> QleQuoteHandle;
		typedef boost::shared_ptr<ObjectHandler::ValueObject> QleProps;

		// inflation curves

		class QleInterpolatedZeroInflationCurve : public ZeroInflationTermStructure {
			public:
				QleInterpolatedZeroInflationCurve(const QleProps& properties, const QuantLib::Date& referenceDate,
						const std::vector<QuantLib::Date>& dates, const std::vector<QuantLib::Real>& rates,
						QuantLib::Frequency frequency, const QuantLib::DayCounter& dayCounter, bool permanent);
		};

		class QleInterpolatedYoYInflationCurve : public YoYInflationTermStructure {
			public:
				QleInterpolatedYoYInflationCurve(const QleProps& properties, const QuantLib::Date& referenceDate,
						const std::vector<QuantLib::Date>& dates, const std::vector<QuantLib::Real>& rates,
						QuantLib::Frequency frequency, const QuantLib::DayCounter& dayCounter, bool permanent);
		};

		class QleSpreadedZeroInflationCurve : public ZeroInflationTermStructure {
			public:
				QleSpreadedZeroInflationCurve(const QleProps& properties, const QleZeroInflHandle& reference,
						const std::vector<QuantLib::Date>& dates, const std::vector<QleQuoteHandle>& spreads, bool permanent);
		};

		class QleSpreadedYoYInflationCurve : public YoYInflationTermStructure {
			public:
				QleSpreadedYoYInflationCurve(const QleProps& properties, const QleYoYInflHandle& reference,
						const std::vector<QuantLib::Date>& dates, const std::vector<QleQuoteHandle>& spreads, bool permanent);
		};

		class QleZeroInflationCurveObserverMoving : public ZeroInflationTermStructure {
			public:
				QleZeroInflationCurveObserverMoving(const QleProps& properties, QuantLib::Natural settlementDays,
						const QuantLib::Calendar& calendar, const QuantLib::DayCounter& dayCounter,
						const QuantLib::Period& observationLag, QuantLib::Frequency frequency,
						const std::vector<QuantLib::Period>& tenors, const std::vector<QleQuoteHandle>& rates, bool permanent);
		};

		class QleYoYInflationCurveObserverMoving : public YoYInflationTermStructure {
			public:
				QleYoYInflationCurveObserverMoving(const QleProps& properties, QuantLib::Natural settlementDays,
						const QuantLib::Calendar& calendar, const QuantLib::DayCounter& dayCounter,
						const QuantLib::Period& observationLag, QuantLib::Frequency frequency,
						const std::vector<QuantLib::Period>& tenors, const std::vector<QleQuoteHandle>& rates, bool permanent);
		};

		// CPI volatility

		class QleConstantCPIVolatility : public CPIVolatilitySurface {
			public:
				QleConstantCPIVolatility(const QleProps& properties, const QleQuoteHandle& vol,
						QuantLib::Natural settlementDays, const QuantLib::Calendar& calendar,
						QuantLib::BusinessDayConvention bdc, const QuantLib::DayCounter& dayCounter,
						const QuantLib::Period& observationLag, QuantLib::Frequency frequency, bool permanent);
		};

		class QleInterpolatedCPIInflationCurve : public ZeroInflationTermStructure {
			public:
				QleInterpolatedCPIInflationCurve(const QleProps& properties, const QuantLib::Date& referenceDate,
						const std::vector<QuantLib::Date>& dates, const std::vector<QuantLib::Real>& cpis, QuantLib::Frequency frequency,
						const QuantLib::DayCounter& dayCounter, bool permanent);
		};

		class QleConstantCPIVolatilityExt : public CPIVolatilitySurface {
			public:
				QleConstantCPIVolatilityExt(const QleProps& properties, QuantLib::Real vol, QuantLib::Natural settlementDays,
						const QuantLib::Calendar& calendar, QuantLib::BusinessDayConvention bdc, const QuantLib::DayCounter& dayCounter,
						const QuantLib::Period& observationLag, QuantLib::Frequency frequency, bool indexIsInterpolated,
						const QuantLib::Date& capFloorStartDate, QuantLib::VolatilityType volType, QuantLib::Real displacement, bool permanent);
		};

		class QleInterpolatedCPIVolatilitySurface : public CPIVolatilitySurface {
			public:
				QleInterpolatedCPIVolatilitySurface(const QleProps& properties, const std::vector<QuantLib::Period>& optionTenors,
						const std::vector<QuantLib::Real>& strikes, const QuantLib::Matrix& vols,
						const boost::shared_ptr<QuantLib::Index>& index, QuantLib::Natural settlementDays,
						const QuantLib::Calendar& calendar, QuantLib::BusinessDayConvention bdc,
						const QuantLib::DayCounter& dayCounter, const QuantLib::Period& observationLag,
						const QuantLib::Date& capFloorStartDate, QuantLib::VolatilityType volatilityType,
						QuantLib::Real displacement, bool permanent);
		};

		class QleCPIPriceVolatilitySurface : public CPIVolatilitySurface {
			public:
				QleCPIPriceVolatilitySurface(const QleProps& properties, QuantExt::PriceQuotePreference priceQuotePreference,
						const QuantLib::Period& observationLag, const QuantLib::Calendar& calendar,
						QuantLib::BusinessDayConvention bdc, const QuantLib::DayCounter& dayCounter,
						const boost::shared_ptr<QuantLib::Index>& index, const QleZeroInflHandle& inflationCurve,
						const QuantLib::Handle<QuantLib::YieldTermStructure>& discountCurve,
						const std::vector<QuantLib::Real>& capStrikes, const std::vector<QuantLib::Real>& floorStrikes,
						const std::vector<QuantLib::Period>& maturities, const QuantLib::Matrix& capPrices,
						const QuantLib::Matrix& floorPrices, bool bachelier, bool quotedInstrumentsAreInterpolated,
						const QuantLib::Date& capFloorStartDate, bool permanent);
		};

		class QleSpreadedCPIVolatilitySurface : public CPIVolatilitySurface {
			public:
				QleSpreadedCPIVolatilitySurface(const QleProps& properties, const QleCPIVolHandle& baseVol,
						const std::vector<QuantLib::Date>& optionDates, const std::vector<QuantLib::Real>& strikes,
						const QuantLib::Matrix& spreads, bool permanent);
		};

		// YoY optionlet volatility

		class QleConstantYoYOptionletVolatility : public YoYOptionletVolatilitySurface {
			public:
				QleConstantYoYOptionletVolatility(const QleProps& properties, QuantLib::Volatility vol,
						QuantLib::Natural settlementDays, const QuantLib::Calendar& calendar,
						QuantLib::BusinessDayConvention bdc, const QuantLib::DayCounter& dayCounter,
						const QuantLib::Period& observationLag, QuantLib::Frequency frequency,
						QuantLib::VolatilityType volatilityType, QuantLib::Real displacement, bool permanent);
		};

		class QleSpreadedYoYVolatilitySurface : public YoYOptionletVolatilitySurface {
			public:
				QleSpreadedYoYVolatilitySurface(const QleProps& properties, const QleYoYVolHandle& baseVol,
						const std::vector<QuantLib::Date>& optionDates, const std::vector<QuantLib::Real>& strikes,
						const QuantLib::Matrix& spreads, bool permanent);
		};

		class QleDynamicYoYOptionletVolatilitySurface : public YoYOptionletVolatilitySurface {
			public:
				QleDynamicYoYOptionletVolatilitySurface(const QleProps& properties, const QleYoYVolHandle& source,
						QuantExt::ReactionToTimeDecay decayMode, bool permanent);
		};

		class QleStrippedYoYInflationOptionletVol : public YoYOptionletVolatilitySurface {
			public:
				QleStrippedYoYInflationOptionletVol(const QleProps& properties, QuantLib::Natural settlementDays,
						const QuantLib::Calendar& calendar, QuantLib::BusinessDayConvention bdc,
						const QuantLib::DayCounter& dayCounter, const QuantLib::Period& observationLag,
						QuantLib::Frequency frequency, const std::vector<QuantLib::Date>& optionletDates,
						const std::vector<QuantLib::Real>& strikes, const QuantLib::Matrix& vols,
						QuantLib::VolatilityType volatilityType, QuantLib::Real displacement, bool permanent);
		};

		// queries

		std::vector<QuantLib::Real> qleZeroInflationTSZeroRate(const QleZeroInflHandle& curve,
				const std::vector<QuantLib::Date>& dates, bool extrapolate);
		std::vector<QuantLib::Real> qleYoYInflationTSYoYRate(const QleYoYInflHandle& curve,
				const std::vector<QuantLib::Date>& dates, bool extrapolate);
		std::vector<QuantLib::Real> qleCPIVolatility(const QleCPIVolHandle& vol,
				const std::vector<QuantLib::Date>& dates, QuantLib::Real strike, bool extrapolate);
		std::vector<QuantLib::Real> qleYoYOptionletVolatility(const QleYoYVolHandle& vol,
				const std::vector<QuantLib::Date>& dates, QuantLib::Real strike, bool extrapolate);

		std::vector<QuantLib::Real> qleCPIPriceVolatilitySurfaceStrikes(const QleCPIVolHandle& surface);
		QuantLib::Matrix qleCPIPriceVolatilitySurfaceVolData(const QleCPIVolHandle& surface);
		std::vector<QuantLib::Date> qleInterpolatedCPIInflationCurveDates(const QleZeroInflHandle& curve);
		std::vector<QuantLib::Real> qleInterpolatedCPIInflationCurveData(const QleZeroInflHandle& curve);

}

#endif
