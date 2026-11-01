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

#ifndef qla_qle_swapinstruments_hpp
#define qla_qle_swapinstruments_hpp

#include <qlo/baseinstruments.hpp>
#include <qlo/leg.hpp>

#include <ql/instruments/bond.hpp>
#include <ql/position.hpp>
#include <ql/math/matrix.hpp>
#include <ql/instruments/vanillaswap.hpp>
#include <ql/instruments/capfloor.hpp>
#include <ql/time/date.hpp>
#include <ql/time/period.hpp>
#include <ql/time/daycounter.hpp>

#include <string>
#include <vector>

namespace QuantLib {
		class Schedule;
		class IborIndex;
		class OvernightIndex;
		class Instrument;
}

namespace QuantLibAddin {

		typedef boost::shared_ptr<ObjectHandler::ValueObject> QleSProps;

		class QleFlexiSwap : public Instrument {
			public:
				QleFlexiSwap(const QleSProps& properties, QuantLib::VanillaSwap::Type type,
										 const std::vector<QuantLib::Real>& fixedNominal,
										 const std::vector<QuantLib::Real>& floatingNominal,
										 const boost::shared_ptr<QuantLib::Schedule>& fixedSchedule,
										 const std::vector<QuantLib::Real>& fixedRate, const QuantLib::DayCounter& fixedDayCount,
										 const boost::shared_ptr<QuantLib::Schedule>& floatingSchedule,
										 const boost::shared_ptr<QuantLib::IborIndex>& iborIndex,
										 const std::vector<QuantLib::Real>& gearing, const std::vector<QuantLib::Real>& spread,
										 const std::vector<QuantLib::Real>& cappedRate, const std::vector<QuantLib::Real>& flooredRate,
										 const QuantLib::DayCounter& floatingDayCount,
										 const std::vector<QuantLib::Real>& lowerNotionalBound,
										 QuantLib::Position::Type optionPosition, bool permanent);
		};

		class QleBalanceGuaranteedSwap : public Instrument {
			public:
				QleBalanceGuaranteedSwap(const QleSProps& properties, QuantLib::VanillaSwap::Type type,
																 const QuantLib::Matrix& trancheNominals,
																 const boost::shared_ptr<QuantLib::Schedule>& nominalSchedule,
																 QuantLib::Natural referencedTranche,
																 const boost::shared_ptr<QuantLib::Schedule>& fixedSchedule,
																 const std::vector<QuantLib::Real>& fixedRate,
																 const QuantLib::DayCounter& fixedDayCount,
																 const boost::shared_ptr<QuantLib::Schedule>& floatingSchedule,
																 const boost::shared_ptr<QuantLib::IborIndex>& iborIndex,
																 const std::vector<QuantLib::Real>& gearing,
																 const std::vector<QuantLib::Real>& spread,
																 const std::vector<QuantLib::Real>& cappedRate,
																 const std::vector<QuantLib::Real>& flooredRate,
																 const QuantLib::DayCounter& floatingDayCount, bool permanent);
		};

		class QleRiskParticipationAgreement : public Instrument {
			public:
				QleRiskParticipationAgreement(const QleSProps& properties, const std::vector<boost::shared_ptr<Leg> >& underlying,
																			const std::vector<bool>& underlyingPayer,
																			const std::vector<std::string>& underlyingCcys,
																			const std::vector<boost::shared_ptr<Leg> >& protectionFee,
																			bool protectionFeePayer, const std::vector<std::string>& protectionFeeCcys,
																			QuantLib::Real participationRate, const QuantLib::Date& protectionStart,
																			const QuantLib::Date& protectionEnd, bool settlesAccrual,
																			QuantLib::Real fixedRecoveryRate, bool permanent);
		};

		class QleRiskParticipationAgreementTLock : public Instrument {
			public:
				QleRiskParticipationAgreementTLock(const QleSProps& properties, const boost::shared_ptr<QuantLib::Bond>& bond, QuantLib::Real bondNotional,
				bool payer, QuantLib::Real referenceRate, const QuantLib::DayCounter& dayCounter, const QuantLib::Date& terminationDate,
				const QuantLib::Date& paymentDate, const std::vector<boost::shared_ptr<Leg> >& protectionFee, bool protectionFeePayer,
				const std::vector<std::string>& protectionFeeCcys, QuantLib::Real participationRate,
				const QuantLib::Date& protectionStart, const QuantLib::Date& protectionEnd, bool settlesAccrual,
				QuantLib::Real fixedRecoveryRate, bool permanent);
		};

		class QleMultiCcyCompositeInstrument : public Instrument {
			public:
				QleMultiCcyCompositeInstrument(const QleSProps& properties,
																			 const std::vector<boost::shared_ptr<QuantLib::Instrument> >& instruments,
																			 const std::vector<QuantLib::Real>& multipliers,
																			 const std::vector<QuantLib::Handle<QuantLib::Quote> >& fxRates, bool permanent);
		};

		class QleMakeAverageOIS : public Instrument {
			public:
				QleMakeAverageOIS(const QleSProps& properties, const QuantLib::Period& swapTenor,
													const boost::shared_ptr<QuantLib::OvernightIndex>& overnightIndex,
													const QuantLib::Period& onTenor, QuantLib::Rate fixedRate, const QuantLib::Period& fixedTenor,
													const QuantLib::DayCounter& fixedDayCounter, const QuantLib::Period& spotLagTenor,
													const QuantLib::Period& forwardStart, bool receiveFixed, QuantLib::Real nominal,
													bool permanent);
		};

		class QleMakeOISCapFloor : public Leg {
			public:
				QleMakeOISCapFloor(const QleSProps& properties, QuantLib::CapFloor::Type type, const QuantLib::Period& tenor,
													 const boost::shared_ptr<QuantLib::OvernightIndex>& index,
													 const QuantLib::Period& rateComputationPeriod, QuantLib::Rate strike,
													 QuantLib::Real nominal, const QuantLib::Date& effectiveDate, bool permanent);
		};

		std::vector<QuantLib::Real> qleFlexiSwapLowerNotionalBound(const boost::shared_ptr<QuantLib::Instrument>& swap);
		std::vector<QuantLib::Real> qleBalanceGuaranteedSwapTrancheNominals(const boost::shared_ptr<QuantLib::Instrument>& swap,
																																				QuantLib::Natural tranche);
		QuantLib::Real qleBalanceGuaranteedSwapTrancheNominal(const boost::shared_ptr<QuantLib::Instrument>& swap,
				QuantLib::Natural tranche, const QuantLib::Date& d);
		std::vector<QuantLib::Date> qleRiskParticipationAgreementMaturity(const boost::shared_ptr<QuantLib::Instrument>& rpa);
		std::vector<QuantLib::Real> qleMultiCcyCompositeMultipliers(const boost::shared_ptr<QuantLib::Instrument>& composite);
		std::vector<QuantLib::Real> qleAverageOISFixedRate(const boost::shared_ptr<QuantLib::Instrument>& swap);

}

#endif
