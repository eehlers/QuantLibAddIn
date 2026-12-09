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

#ifndef qla_qle_bondinstruments_hpp
#define qla_qle_bondinstruments_hpp

#include <qlo/baseinstruments.hpp>
#include <qlo/bonds.hpp>
#include <qlo/leg.hpp>

#include <ql/currency.hpp>
#include <ql/time/date.hpp>
#include <ql/time/calendar.hpp>

#include <string>
#include <vector>

namespace QuantLib {
		class Index;
		class IborIndex;
		class Bond;
		class StrikedTypePayoff;
		class Exercise;
		class Instrument;
}

namespace QuantLibAddin {

		typedef boost::shared_ptr<ObjectHandler::ValueObject> QleBProps;

		class QleMoneyMarketFuture : public Instrument {
			public:
				QleMoneyMarketFuture(const QleBProps& properties, const boost::shared_ptr<QuantLib::IborIndex>& index,
														 const QuantLib::Date& valueDate, const QuantLib::Date& maturityDate,
														 QuantLib::Real convexityAdjustment, bool permanent);
		};

		class QleBondFuture : public Instrument {
			public:
				QleBondFuture(const QleBProps& properties, const boost::shared_ptr<QuantLib::Index>& index,
											QuantLib::Real contractNotional, bool isLong, const QuantLib::Date& futureSettlement,
											bool physicalSettlement, bool permanent);
		};

		class QleBondFutureOption : public Instrument {
			public:
				QleBondFutureOption(const QleBProps& properties, const boost::shared_ptr<QuantLib::StrikedTypePayoff>& payoff,
														const boost::shared_ptr<QuantLib::Exercise>& exercise, bool permanent);
		};

		class QleBondRepo : public Instrument {
			public:
				QleBondRepo(const QleBProps& properties, const boost::shared_ptr<Leg>& cashLeg, bool cashLegPays,
										const boost::shared_ptr<QuantLib::Bond>& security, QuantLib::Real securityMultiplier,
										bool permanent);
		};

		class QleForwardBondLockRate : public Instrument {
			public:
				QleForwardBondLockRate(const QleBProps& properties, const boost::shared_ptr<QuantLib::Bond>& underlying, QuantLib::Real lockRate,
						const QuantLib::DayCounter& lockRateDayCounter, bool longInForward, const QuantLib::Date& fwdMaturityDate,
						const QuantLib::Date& fwdSettlementDate, bool isPhysicallySettled, bool knockOut, bool settlementDirty,
						QuantLib::Real compensationPayment, const QuantLib::Date& compensationPaymentDate, bool isLong,
						const QuantLib::Currency& bondCurrency, QuantLib::Real bondNotional, QuantLib::Real dv01, bool permanent);
		};

		class QleForwardBond : public Instrument {
			public:
				QleForwardBond(const QleBProps& properties, const boost::shared_ptr<QuantLib::Bond>& underlying,
											 QuantLib::Real strikeAmount, const QuantLib::Date& fwdMaturityDate,
											 const QuantLib::Date& fwdSettlementDate, bool isPhysicallySettled, bool knockOut,
											 bool settlementDirty, QuantLib::Real compensationPayment,
											 const QuantLib::Date& compensationPaymentDate, bool isLong,
											 const QuantLib::Currency& bondCurrency, QuantLib::Real bondNotional, bool permanent);
		};

		class QleBondTRS : public Instrument {
			public:
				QleBondTRS(const QleBProps& properties, const boost::shared_ptr<QuantLib::Index>& bondIndex,
									 QuantLib::Real bondNotional, QuantLib::Real initialPrice,
									 const std::vector<boost::shared_ptr<Leg> >& fundingLegs, bool payTotalReturnLeg,
									 const std::vector<QuantLib::Date>& valuationDates, const std::vector<QuantLib::Date>& paymentDates,
									 bool permanent);
		};

		class QleBondOption : public Instrument {
			public:
				QleBondOption(const QleBProps& properties, const boost::shared_ptr<QuantLib::Bond>& underlying,
											const std::vector<QuantLib::Date>& callDates, const std::vector<QuantLib::Real>& callPrices,
											const std::vector<QuantLib::Date>& putDates, const std::vector<QuantLib::Real>& putPrices,
											bool knocksOutOnDefault, bool permanent);
		};

		class QleCallableBond : public Bond {
			public:
				QleCallableBond(const QleBProps& properties, const std::string& description,
												const QuantLib::Currency& currency, QuantLib::Natural settlementDays,
												const QuantLib::Calendar& calendar, const QuantLib::Date& issueDate,
												const boost::shared_ptr<Leg>& coupons, const std::vector<QuantLib::Date>& callDates,
												const std::vector<QuantLib::Real>& callPrices, const std::vector<QuantLib::Date>& putDates,
												const std::vector<QuantLib::Real>& putPrices, bool perpetual, bool permanent);
		};

		class QleConvertibleBond : public Bond {
			public:
				QleConvertibleBond(const QleBProps& properties, const std::string& description,
													 const QuantLib::Currency& currency, QuantLib::Natural settlementDays,
													 const QuantLib::Calendar& calendar, const QuantLib::Date& issueDate,
													 const boost::shared_ptr<Leg>& coupons, const boost::shared_ptr<QuantLib::Exercise>& exercise,
													 QuantLib::Real conversionRatio, const std::vector<QuantLib::Date>& callDates,
													 const std::vector<QuantLib::Real>& callPrices, bool permanent);
		};

		std::vector<QuantLib::Date> qleMoneyMarketFutureDates(const boost::shared_ptr<QuantLib::Instrument>& future);
		std::vector<QuantLib::Real> qleBondFutureContractNotional(const boost::shared_ptr<QuantLib::Instrument>& future);
		std::vector<QuantLib::Real> qleBondRepoSecurityMultiplier(const boost::shared_ptr<QuantLib::Instrument>& repo);
		std::vector<QuantLib::Real> qleBondTRSPriceNotional(const boost::shared_ptr<QuantLib::Instrument>& trs);
		std::vector<QuantLib::Date> qleCallableBondCallDates(const boost::shared_ptr<QuantLib::Instrument>& bond);
		std::vector<QuantLib::Real> qleConvertibleBondConversionRatio(const boost::shared_ptr<QuantLib::Instrument>& bond);

}

#endif
