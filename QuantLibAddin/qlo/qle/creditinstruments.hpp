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

#ifndef qla_qle_creditinstruments_hpp
#define qla_qle_creditinstruments_hpp

#include <qlo/baseinstruments.hpp>
#include <qlo/leg.hpp>

#include <ql/currency.hpp>
#include <ql/default.hpp>
#include <ql/settings.hpp>
#include <ql/instruments/swaption.hpp>
#include <ql/time/date.hpp>
#include <ql/time/period.hpp>
#include <ql/time/daycounter.hpp>
#include <ql/time/businessdayconvention.hpp>

#include <string>
#include <vector>

namespace QuantLib {
		class Schedule;
		class Exercise;
		class Instrument;
		class CreditDefaultSwap;
}

namespace QuantLibAddin {

		typedef boost::shared_ptr<ObjectHandler::ValueObject> QleCProps;

		class QleCdsOption : public Instrument {
			public:
				QleCdsOption(const QleCProps& properties, const boost::shared_ptr<QuantLib::CreditDefaultSwap>& swap,
										 const boost::shared_ptr<QuantLib::Exercise>& exercise, bool knocksOut, QuantLib::Real strike,
										 const std::string& strikeType, QuantLib::Settlement::Type settlementType, bool permanent);
		};

		class QleIndexCreditDefaultSwap : public Instrument {
			public:
				QleIndexCreditDefaultSwap(const QleCProps& properties, QuantLib::Protection::Side side, QuantLib::Real notional,
																	const std::vector<QuantLib::Real>& underlyingNotionals, QuantLib::Rate upfront,
																	QuantLib::Rate spread, const boost::shared_ptr<QuantLib::Schedule>& schedule,
																	QuantLib::BusinessDayConvention paymentConvention,
																	const QuantLib::DayCounter& dayCounter, bool settlesAccrual, bool paysAtDefaultTime,
																	const QuantLib::Date& protectionStart, const QuantLib::Date& upfrontDate,
																	bool permanent);
		};

		class QleIndexCdsOption : public Instrument {
			public:
				QleIndexCdsOption(const QleCProps& properties, const boost::shared_ptr<QuantLib::Instrument>& swap,
													const boost::shared_ptr<QuantLib::Exercise>& exercise, QuantLib::Real strike,
													const std::string& strikeType, QuantLib::Settlement::Type settlementType,
													QuantLib::Real tradeDateNotional, QuantLib::Real realisedFep,
													const QuantLib::Period& indexTerm, bool permanent);
		};

		class QleMakeCreditDefaultSwap : public Instrument {
			public:
				QleMakeCreditDefaultSwap(const QleCProps& properties, const QuantLib::Date& termDate, QuantLib::Real couponRate,
																 QuantLib::Real upfrontRate, QuantLib::Protection::Side side, QuantLib::Real nominal,
																 const QuantLib::Period& couponTenor, const QuantLib::DayCounter& dayCounter,
																 bool settlesAccrual, bool paysAtDefaultTime, bool rebatesAccrual, bool permanent);
		};

		class QleMakeCreditDefaultSwapTenor : public Instrument {
			public:
				QleMakeCreditDefaultSwapTenor(const QleCProps& properties, const QuantLib::Period& tenor, QuantLib::Real couponRate,
																			QuantLib::Real upfrontRate, QuantLib::Protection::Side side, QuantLib::Real nominal,
																			const QuantLib::Period& couponTenor, const QuantLib::DayCounter& dayCounter,
																			bool settlesAccrual, bool paysAtDefaultTime, bool rebatesAccrual, bool permanent);
		};

		class QleCreditLinkedSwap : public Instrument {
			public:
				QleCreditLinkedSwap(const QleCProps& properties, const std::vector<boost::shared_ptr<Leg> >& legs,
														const std::vector<bool>& legPayers, const std::vector<std::string>& legTypes,
														bool settlesAccrual, QuantLib::Real fixedRecoveryRate,
														const std::string& defaultPaymentTime, const QuantLib::Currency& currency, bool permanent);
		};

		std::vector<QuantLib::Real> qleCdsOptionUnderlyingSpread(const boost::shared_ptr<QuantLib::Instrument>& option);
		std::vector<QuantLib::Real> qleIndexCdsUnderlyingNotionals(const boost::shared_ptr<QuantLib::Instrument>& swap);
		std::vector<QuantLib::Real> qleIndexCdsOptionUnderlyingNotional(const boost::shared_ptr<QuantLib::Instrument>& option);
		std::vector<QuantLib::Date> qleCreditLinkedSwapMaturity(const boost::shared_ptr<QuantLib::Instrument>& swap);

}

#endif
