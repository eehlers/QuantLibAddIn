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

#ifndef qla_qle_optioninstruments_hpp
#define qla_qle_optioninstruments_hpp

#include <qlo/baseinstruments.hpp>
#include <qlo/exercise.hpp>
#include <qlo/leg.hpp>

#include <ql/currency.hpp>
#include <ql/position.hpp>
#include <ql/option.hpp>
#include <ql/settings.hpp>
#include <ql/instruments/swaption.hpp>
#include <ql/time/date.hpp>
#include <ql/time/calendar.hpp>
#include <ql/time/businessdayconvention.hpp>

#include <string>
#include <vector>

namespace QuantLib {
		class Schedule;
		class Swap;
		class StrikedTypePayoff;
		class Exercise;
		class Instrument;
}

namespace QuantLibAddin {

		typedef boost::shared_ptr<ObjectHandler::ValueObject> QleOProps;

		class QleCashSettledAmericanOptionLag : public Instrument {
			public:
				QleCashSettledAmericanOptionLag(const QleOProps& properties, QuantLib::Option::Type type, QuantLib::Real strike, const QuantLib::Date& expiryDate,
						QuantLib::Natural paymentLag, const QuantLib::Calendar& paymentCalendar, QuantLib::BusinessDayConvention paymentConvention, bool automaticExercise, bool exercised, QuantLib::Real priceAtExercise, bool permanent);
		};

		class QleCashSettledAmericanOptionDigital : public Instrument {
			public:
				QleCashSettledAmericanOptionDigital(const QleOProps& properties, QuantLib::Option::Type type, QuantLib::Real strike, QuantLib::Real cashPayoff,
						const QuantLib::Date& expiryDate, const QuantLib::Date& paymentDate, bool automaticExercise, bool exercised, QuantLib::Real priceAtExercise, bool permanent);
		};

		class QleCashSettledAmericanOption : public Instrument {
			public:
				QleCashSettledAmericanOption(const QleOProps& properties, QuantLib::Option::Type type, QuantLib::Real strike,
																		 const QuantLib::Date& expiryDate, const QuantLib::Date& paymentDate,
																		 bool automaticExercise, bool exercised, QuantLib::Real priceAtExercise,
																		 bool permanent);
		};

		class QleCliquetOption : public Instrument {
			public:
				QleCliquetOption(const QleOProps& properties, const boost::shared_ptr<QuantLib::StrikedTypePayoff>& payoff,
												 const boost::shared_ptr<QuantLib::Exercise>& maturity,
												 const std::vector<QuantLib::Date>& valuationDates, const QuantLib::Date& paymentDate,
												 QuantLib::Real notional, QuantLib::Position::Type longShort, QuantLib::Real localCap,
												 QuantLib::Real localFloor, QuantLib::Real globalCap, QuantLib::Real globalFloor,
												 bool permanent);
		};

		class QleOutperformanceOption : public Instrument {
			public:
				QleOutperformanceOption(const QleOProps& properties, const boost::shared_ptr<QuantLib::Exercise>& exercise,
																QuantLib::Option::Type optionType, QuantLib::Real strikeReturn,
																QuantLib::Real initialValue1, QuantLib::Real initialValue2, QuantLib::Real notional,
																QuantLib::Real knockInPrice, QuantLib::Real knockOutPrice, bool permanent);
		};

		class QleGenericSwaption : public Instrument {
			public:
				QleGenericSwaption(const QleOProps& properties, const boost::shared_ptr<QuantLib::Swap>& swap,
													 const boost::shared_ptr<QuantLib::Exercise>& exercise,
													 QuantLib::Settlement::Type delivery, bool permanent);
		};

		class QleMultiLegOption : public Instrument {
			public:
				QleMultiLegOption(const QleOProps& properties, const std::vector<boost::shared_ptr<Leg> >& legs,
													const std::vector<bool>& payer, const std::vector<QuantLib::Currency>& currencies,
													const boost::shared_ptr<QuantLib::Exercise>& exercise,
													QuantLib::Settlement::Type settlementType, bool permanent);
		};

		class QlePairwiseVarianceSwap : public Instrument {
			public:
				QlePairwiseVarianceSwap(const QleOProps& properties, QuantLib::Position::Type position, QuantLib::Real strike1,
																QuantLib::Real strike2, QuantLib::Real basketStrike, QuantLib::Real notional1,
																QuantLib::Real notional2, QuantLib::Real basketNotional, QuantLib::Real cap,
																QuantLib::Real floor, QuantLib::Real payoffLimit, QuantLib::Integer accrualLag,
																const boost::shared_ptr<QuantLib::Schedule>& valuationSchedule,
																const boost::shared_ptr<QuantLib::Schedule>& laggedValuationSchedule,
																const QuantLib::Date& settlementDate, bool permanent);
		};

		class QleRebatedExercise : public Exercise {
			public:
				QleRebatedExercise(const QleOProps& properties, const boost::shared_ptr<QuantLib::Exercise>& exercise,
													 const std::vector<QuantLib::Real>& rebates, QuantLib::Natural rebateSettlementDays,
													 const QuantLib::Calendar& rebatePaymentCalendar,
													 QuantLib::BusinessDayConvention rebatePaymentConvention, bool permanent);
		};

		std::vector<QuantLib::Real> qleRebatedExerciseRebates(const boost::shared_ptr<QuantLib::Exercise>& exercise);
		std::vector<QuantLib::Date> qleRebatedExercisePaymentDates(const boost::shared_ptr<QuantLib::Exercise>& exercise);
		QuantLib::Date qleRebatedExercisePaymentDate(const boost::shared_ptr<QuantLib::Exercise>& exercise,
				const QuantLib::Date& exerciseDate);
		std::vector<QuantLib::Date> qleCliquetValuationDates(const boost::shared_ptr<QuantLib::Instrument>& option);
		std::vector<QuantLib::Real> qleOutperformanceOptionData(const boost::shared_ptr<QuantLib::Instrument>& option);
		std::vector<QuantLib::Date> qleMultiLegOptionMaturityDate(const boost::shared_ptr<QuantLib::Instrument>& option);
		std::vector<QuantLib::Real> qlePairwiseVarianceSwapStrikes(const boost::shared_ptr<QuantLib::Instrument>& swap);

}

#endif
