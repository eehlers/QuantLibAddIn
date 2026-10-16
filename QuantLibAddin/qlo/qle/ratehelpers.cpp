/* -*- mode: c++; tab-width: 4; indent-tabs-mode: nil; c-basic-offset: 4 -*- */

/*
 Copyright (C) 2025 Eric Ehlers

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

#ifdef HAVE_CONFIG_H
#include <qlo/config.hpp>
#endif

#include <qlo/qle/ratehelpers.hpp>

#include <ql/indexes/iborindex.hpp>
#include <ql/currency.hpp>

#include <qle/termstructures/immfraratehelper.hpp>
#include <qle/termstructures/brlcdiratehelper.hpp>
#include <qle/indexes/ibor/brlcdi.hpp>
#include <qle/termstructures/oisratehelper.hpp>
#include <qle/termstructures/averageoisratehelper.hpp>
#include <qle/termstructures/basistwoswaphelper.hpp>
#include <qle/termstructures/subperiodsswaphelper.hpp>
#include <qle/termstructures/tenorbasisswaphelper.hpp>
#include <qle/termstructures/crossccybasisswaphelper.hpp>
#include <qle/termstructures/crossccybasismtmresetswaphelper.hpp>
#include <qle/termstructures/crossccyfixfloatswaphelper.hpp>
#include <qle/termstructures/crossccyfixfloatmtmresetswaphelper.hpp>

#include <oh/repository.hpp>

using ObjectHandler::ValueObject;
using ObjectHandler::convert2;
using boost::shared_ptr;

namespace QuantLibAddin {

		// Coerce the associated Rate object's ID into a string (empty on failure),
		// mirroring the helper of the same purpose in ratehelpers.cpp.
		namespace {
				std::string quoteId(const ObjectHandler::property_t& p) {
						try {
								return convert2<std::string>(p);
						} catch (...) {
								return std::string();
						}
				}
		}

		namespace {
				boost::shared_ptr<QuantExt::BRLCdi> toBRLCdi(const shared_ptr<QuantLib::OvernightIndex>& i) {
						auto b = boost::dynamic_pointer_cast<QuantExt::BRLCdi>(i);
						QL_REQUIRE(b, "index must be a BRLCdi index (see qleBRLCdi)");
						return b;
				}
		}

		QleBRLCdiRateHelper::QleBRLCdiRateHelper(
						const shared_ptr<ValueObject>& properties,
						const QuantLib::Period& swapTenor,
						const QuantLib::Handle<QuantLib::Quote>& fixedRate,
						const shared_ptr<QuantLib::OvernightIndex>& brlCdiIndex,
						const QuantLib::Handle<QuantLib::YieldTermStructure>& discountingCurve,
						bool telescopicValueDates,
						bool permanent)
		: RateHelper(properties, permanent) {
				libraryObject_ = shared_ptr<QuantLib::RateHelper>(new
						QuantExt::BRLCdiRateHelper(swapTenor, fixedRate, toBRLCdi(brlCdiIndex), !brlCdiIndex->forwardingTermStructure().empty(),
								discountingCurve, !discountingCurve.empty(), telescopicValueDates));
				quoteName_ = quoteId(properties->getSystemProperty("FixedRate"));
		}

		QleDatedBRLCdiRateHelper::QleDatedBRLCdiRateHelper(
						const shared_ptr<ValueObject>& properties,
						const QuantLib::Date& startDate,
						const QuantLib::Date& endDate,
						const QuantLib::Handle<QuantLib::Quote>& fixedRate,
						const shared_ptr<QuantLib::OvernightIndex>& brlCdiIndex,
						const QuantLib::Handle<QuantLib::YieldTermStructure>& discountingCurve,
						bool telescopicValueDates,
						bool permanent)
		: RateHelper(properties, permanent) {
				libraryObject_ = shared_ptr<QuantLib::RateHelper>(new
						QuantExt::DatedBRLCdiRateHelper(startDate, endDate, fixedRate, toBRLCdi(brlCdiIndex), !brlCdiIndex->forwardingTermStructure().empty(),
								discountingCurve, !discountingCurve.empty(), telescopicValueDates));
				quoteName_ = quoteId(properties->getSystemProperty("FixedRate"));
		}

		ImmFraRateHelper::ImmFraRateHelper(
						const shared_ptr<ValueObject>& properties,
						const QuantLib::Handle<QuantLib::Quote>& rate,
						QuantLib::Size imm1,
						QuantLib::Size imm2,
						const shared_ptr<QuantLib::IborIndex>& iborIndex,
						bool permanent)
		: RateHelper(properties, permanent) {
				libraryObject_ = shared_ptr<QuantLib::RateHelper>(new
						QuantExt::ImmFraRateHelper(rate, imm1, imm2, iborIndex));
				quoteName_ = quoteId(properties->getSystemProperty("Rate"));
		}

		QxOISRateHelper::QxOISRateHelper(
						const shared_ptr<ValueObject>& properties,
						QuantLib::Natural settlementDays,
						const QuantLib::Period& swapTenor,
						const QuantLib::Handle<QuantLib::Quote>& fixedRate,
						const shared_ptr<QuantLib::OvernightIndex>& overnightIndex,
						const QuantLib::DayCounter& fixedDayCounter,
						const QuantLib::Calendar& fixedCalendar,
						QuantLib::Natural paymentLag,
						QuantLib::Frequency paymentFrequency,
						QuantLib::BusinessDayConvention fixedConvention,
						QuantLib::BusinessDayConvention paymentAdjustment,
						QuantLib::DateGeneration::Rule rule,
						const QuantLib::Handle<QuantLib::YieldTermStructure>& discountingCurve,
						bool telescopicValueDates,
						bool onIndexGiven,
						bool permanent)
		: RateHelper(properties, permanent) {
				libraryObject_ = shared_ptr<QuantLib::RateHelper>(new
						QuantExt::OISRateHelper(settlementDays, swapTenor, fixedRate,
								overnightIndex, onIndexGiven,
								fixedDayCounter, fixedCalendar, paymentLag,
								false, paymentFrequency, fixedConvention,
								paymentAdjustment, rule, discountingCurve,
								!discountingCurve.empty(), telescopicValueDates));
				quoteName_ = quoteId(properties->getSystemProperty("FixedRate"));
		}

		QxDatedOISRateHelper::QxDatedOISRateHelper(
						const shared_ptr<ValueObject>& properties,
						const QuantLib::Date& startDate,
						const QuantLib::Date& endDate,
						const QuantLib::Handle<QuantLib::Quote>& fixedRate,
						const shared_ptr<QuantLib::OvernightIndex>& overnightIndex,
						const QuantLib::DayCounter& fixedDayCounter,
						const QuantLib::Calendar& fixedCalendar,
						QuantLib::Natural paymentLag,
						QuantLib::Frequency paymentFrequency,
						QuantLib::BusinessDayConvention fixedConvention,
						QuantLib::BusinessDayConvention paymentAdjustment,
						QuantLib::DateGeneration::Rule rule,
						const QuantLib::Handle<QuantLib::YieldTermStructure>& discountingCurve,
						bool telescopicValueDates,
						bool permanent)
		: RateHelper(properties, permanent) {
				libraryObject_ = shared_ptr<QuantLib::RateHelper>(new
						QuantExt::DatedOISRateHelper(startDate, endDate, fixedRate,
								overnightIndex, overnightIndex != nullptr,
								fixedDayCounter, fixedCalendar, paymentLag,
								paymentFrequency, fixedConvention, paymentAdjustment,
								rule, discountingCurve, !discountingCurve.empty(),
								telescopicValueDates));
				quoteName_ = quoteId(properties->getSystemProperty("FixedRate"));
		}

		AverageOISRateHelper::AverageOISRateHelper(
						const shared_ptr<ValueObject>& properties,
						const QuantLib::Handle<QuantLib::Quote>& fixedRate,
						const QuantLib::Period& spotLagTenor,
						const QuantLib::Period& swapTenor,
						const QuantLib::Period& fixedTenor,
						const QuantLib::DayCounter& fixedDayCounter,
						const QuantLib::Calendar& fixedCalendar,
						QuantLib::BusinessDayConvention fixedConvention,
						QuantLib::BusinessDayConvention fixedPaymentAdjustment,
						const shared_ptr<QuantLib::OvernightIndex>& overnightIndex,
						const QuantLib::Period& onTenor,
						const QuantLib::Handle<QuantLib::Quote>& onSpread,
						QuantLib::Natural rateCutoff,
						const QuantLib::Handle<QuantLib::YieldTermStructure>& discountCurve,
						bool onIndexGiven,
						bool permanent)
		: RateHelper(properties, permanent) {
				libraryObject_ = shared_ptr<QuantLib::RateHelper>(new
						QuantExt::AverageOISRateHelper(fixedRate, spotLagTenor, swapTenor,
								fixedTenor, fixedDayCounter, fixedCalendar, fixedConvention,
								fixedPaymentAdjustment, overnightIndex,
								onIndexGiven, onTenor, onSpread, rateCutoff,
								discountCurve, !discountCurve.empty()));
				quoteName_ = quoteId(properties->getSystemProperty("FixedRate"));
		}

		BasisTwoSwapHelper::BasisTwoSwapHelper(
						const shared_ptr<ValueObject>& properties,
						const QuantLib::Handle<QuantLib::Quote>& spread,
						const QuantLib::Period& swapTenor,
						const QuantLib::Calendar& calendar,
						QuantLib::Frequency longFixedFrequency,
						QuantLib::BusinessDayConvention longFixedConvention,
						const QuantLib::DayCounter& longFixedDayCount,
						const shared_ptr<QuantLib::IborIndex>& longIndex,
						QuantLib::Frequency shortFixedFrequency,
						QuantLib::BusinessDayConvention shortFixedConvention,
						const QuantLib::DayCounter& shortFixedDayCount,
						const shared_ptr<QuantLib::IborIndex>& shortIndex,
						bool longMinusShort,
						const QuantLib::Handle<QuantLib::YieldTermStructure>& discountingCurve,
						bool longIndexGiven,
						bool shortIndexGiven,
						bool permanent)
		: RateHelper(properties, permanent) {
				libraryObject_ = shared_ptr<QuantLib::RateHelper>(new
						QuantExt::BasisTwoSwapHelper(spread, swapTenor, calendar,
								longFixedFrequency, longFixedConvention, longFixedDayCount,
								longIndex, longIndexGiven,
								shortFixedFrequency, shortFixedConvention, shortFixedDayCount,
								shortIndex, longMinusShort, shortIndexGiven,
								discountingCurve, !discountingCurve.empty()));
				quoteName_ = quoteId(properties->getSystemProperty("Spread"));
		}

		SubPeriodsSwapHelper::SubPeriodsSwapHelper(
						const shared_ptr<ValueObject>& properties,
						const QuantLib::Handle<QuantLib::Quote>& spread,
						const QuantLib::Period& swapTenor,
						const QuantLib::Period& fixedTenor,
						const QuantLib::Calendar& fixedCalendar,
						const QuantLib::DayCounter& fixedDayCount,
						QuantLib::BusinessDayConvention fixedConvention,
						const QuantLib::Period& floatPayTenor,
						const shared_ptr<QuantLib::IborIndex>& iborIndex,
						const QuantLib::DayCounter& floatDayCount,
						const QuantLib::Handle<QuantLib::YieldTermStructure>& discountingCurve,
						QuantExt::SubPeriodsCoupon1::Type type,
						bool permanent)
		: RateHelper(properties, permanent) {
				libraryObject_ = shared_ptr<QuantLib::RateHelper>(new
						QuantExt::SubPeriodsSwapHelper(spread, swapTenor, fixedTenor,
								fixedCalendar, fixedDayCount, fixedConvention, floatPayTenor,
								iborIndex, floatDayCount, discountingCurve, type));
				quoteName_ = quoteId(properties->getSystemProperty("Spread"));
		}

		TenorBasisSwapHelper::TenorBasisSwapHelper(
						const shared_ptr<ValueObject>& properties,
						const QuantLib::Handle<QuantLib::Quote>& spread,
						const QuantLib::Period& swapTenor,
						const shared_ptr<QuantLib::IborIndex>& payIndex,
						const shared_ptr<QuantLib::IborIndex>& receiveIndex,
						const QuantLib::Handle<QuantLib::YieldTermStructure>& discountingCurve,
						bool spreadOnRec,
						bool includeSpread,
						const QuantLib::Period& payFrequency,
						const QuantLib::Period& recFrequency,
						bool telescopicValueDates,
						QuantExt::SubPeriodsCoupon1::Type type,
						bool payIndexGiven,
						bool receiveIndexGiven,
						bool permanent)
		: RateHelper(properties, permanent) {
				libraryObject_ = shared_ptr<QuantLib::RateHelper>(new
						QuantExt::TenorBasisSwapHelper(spread, swapTenor, payIndex,
								receiveIndex, discountingCurve, payIndexGiven,
								receiveIndexGiven, !discountingCurve.empty(),
								spreadOnRec, includeSpread, payFrequency, recFrequency,
								telescopicValueDates, type));
				quoteName_ = quoteId(properties->getSystemProperty("Spread"));
		}

		CrossCcyBasisSwapHelper::CrossCcyBasisSwapHelper(
						const shared_ptr<ValueObject>& properties,
						const QuantLib::Handle<QuantLib::Quote>& spreadQuote,
						const QuantLib::Handle<QuantLib::Quote>& spotFX,
						QuantLib::Natural settlementDays,
						const QuantLib::Calendar& settlementCalendar,
						const QuantLib::Period& swapTenor,
						QuantLib::BusinessDayConvention rollConvention,
						const shared_ptr<QuantLib::IborIndex>& flatIndex,
						const shared_ptr<QuantLib::IborIndex>& spreadIndex,
						const QuantLib::Handle<QuantLib::YieldTermStructure>& flatDiscountCurve,
						const QuantLib::Handle<QuantLib::YieldTermStructure>& spreadDiscountCurve,
						bool eom,
						bool flatIsDomestic,
						QuantLib::Natural fxSettleDays,
						const QuantLib::Calendar& fxSettleCalendar,
						bool telescopicValueDates,
						bool permanent)
		: RateHelper(properties, permanent) {
				libraryObject_ = shared_ptr<QuantLib::RateHelper>(new
						QuantExt::CrossCcyBasisSwapHelper(spreadQuote, spotFX,
								settlementDays, settlementCalendar, swapTenor, rollConvention,
								flatIndex, spreadIndex, flatDiscountCurve, spreadDiscountCurve,
								flatIndex != nullptr, spreadIndex != nullptr,
								!flatDiscountCurve.empty(), !spreadDiscountCurve.empty(),
								eom, flatIsDomestic, QuantLib::ext::nullopt, QuantLib::ext::nullopt, 0.0, 1.0, 1.0,
								QuantLib::Calendar(), QuantLib::Calendar(),
								std::vector<QuantLib::Natural>(1, fxSettleDays),
								std::vector<QuantLib::Calendar>(1, fxSettleCalendar), 0, 0,
								QuantLib::ext::nullopt, QuantLib::ext::nullopt, QuantLib::ext::nullopt,
								QuantLib::ext::nullopt, QuantLib::ext::nullopt, QuantLib::ext::nullopt,
								QuantLib::ext::nullopt, QuantLib::ext::nullopt, QuantLib::ext::nullopt,
								QuantLib::ext::nullopt, telescopicValueDates));
				quoteName_ = quoteId(properties->getSystemProperty("SpreadQuote"));
		}

		CrossCcyBasisMtMResetSwapHelper::CrossCcyBasisMtMResetSwapHelper(
						const shared_ptr<ValueObject>& properties,
						const QuantLib::Handle<QuantLib::Quote>& spreadQuote,
						const QuantLib::Handle<QuantLib::Quote>& spotFX,
						QuantLib::Natural settlementDays,
						const QuantLib::Calendar& settlementCalendar,
						const QuantLib::Period& swapTenor,
						QuantLib::BusinessDayConvention rollConvention,
						const shared_ptr<QuantLib::IborIndex>& foreignCcyIndex,
						const shared_ptr<QuantLib::IborIndex>& domesticCcyIndex,
						const QuantLib::Handle<QuantLib::YieldTermStructure>& foreignCcyDiscountCurve,
						const QuantLib::Handle<QuantLib::YieldTermStructure>& domesticCcyDiscountCurve,
						bool eom,
						bool spreadOnForeignCcy,
						QuantLib::Natural fxSettleDays,
						const QuantLib::Calendar& fxSettleCalendar,
						bool telescopicValueDates,
						bool permanent)
		: RateHelper(properties, permanent) {
				libraryObject_ = shared_ptr<QuantLib::RateHelper>(new
						QuantExt::CrossCcyBasisMtMResetSwapHelper(spreadQuote, spotFX,
								settlementDays, settlementCalendar, swapTenor, rollConvention,
								foreignCcyIndex, domesticCcyIndex, foreignCcyDiscountCurve,
								domesticCcyDiscountCurve, foreignCcyIndex != nullptr,
								domesticCcyIndex != nullptr, !foreignCcyDiscountCurve.empty(),
								!domesticCcyDiscountCurve.empty(),
								QuantLib::Handle<QuantLib::YieldTermStructure>(),
								QuantLib::Handle<QuantLib::YieldTermStructure>(),
								eom, spreadOnForeignCcy, QuantLib::ext::nullopt, QuantLib::ext::nullopt, 0, 0,
								std::vector<QuantLib::Natural>(1, fxSettleDays),
								std::vector<QuantLib::Calendar>(1, fxSettleCalendar),
								QuantLib::ext::nullopt, QuantLib::ext::nullopt, QuantLib::ext::nullopt,
								QuantLib::ext::nullopt, QuantLib::ext::nullopt, QuantLib::ext::nullopt,
								QuantLib::ext::nullopt, QuantLib::ext::nullopt, QuantLib::ext::nullopt,
								QuantLib::ext::nullopt, telescopicValueDates));
				quoteName_ = quoteId(properties->getSystemProperty("SpreadQuote"));
		}

		CrossCcyFixFloatSwapHelper::CrossCcyFixFloatSwapHelper(
						const shared_ptr<ValueObject>& properties,
						const QuantLib::Handle<QuantLib::Quote>& rate,
						const QuantLib::Handle<QuantLib::Quote>& spotFx,
						QuantLib::Natural settlementDays,
						const QuantLib::Calendar& paymentCalendar,
						QuantLib::BusinessDayConvention paymentConvention,
						const QuantLib::Period& tenor,
						const QuantLib::Currency& fixedCurrency,
						QuantLib::Frequency fixedFrequency,
						QuantLib::BusinessDayConvention fixedConvention,
						const QuantLib::DayCounter& fixedDayCount,
						const shared_ptr<QuantLib::IborIndex>& index,
						const QuantLib::Handle<QuantLib::YieldTermStructure>& floatDiscount,
						const QuantLib::Handle<QuantLib::Quote>& spread,
						bool endOfMonth,
						bool permanent)
		: RateHelper(properties, permanent) {
				libraryObject_ = shared_ptr<QuantLib::RateHelper>(new
						QuantExt::CrossCcyFixFloatSwapHelper(rate, spotFx, settlementDays,
								paymentCalendar, paymentConvention, tenor, fixedCurrency,
								fixedFrequency, fixedConvention, fixedDayCount, index,
								floatDiscount, spread, endOfMonth));
				quoteName_ = quoteId(properties->getSystemProperty("Rate"));
		}

		CrossCcyFixFloatMtMResetSwapHelper::CrossCcyFixFloatMtMResetSwapHelper(
						const shared_ptr<ValueObject>& properties,
						const QuantLib::Handle<QuantLib::Quote>& rate,
						const QuantLib::Handle<QuantLib::Quote>& spotFx,
						QuantLib::Natural settlementDays,
						const QuantLib::Calendar& paymentCalendar,
						QuantLib::BusinessDayConvention paymentConvention,
						const QuantLib::Period& tenor,
						const QuantLib::Currency& fixedCurrency,
						QuantLib::Frequency fixedFrequency,
						QuantLib::BusinessDayConvention fixedConvention,
						const QuantLib::DayCounter& fixedDayCount,
						const shared_ptr<QuantLib::IborIndex>& index,
						const QuantLib::Handle<QuantLib::YieldTermStructure>& floatDiscount,
						const QuantLib::Handle<QuantLib::Quote>& spread,
						bool endOfMonth,
						bool resetsOnFloatLeg,
						bool permanent)
		: RateHelper(properties, permanent) {
				libraryObject_ = shared_ptr<QuantLib::RateHelper>(new
						QuantExt::CrossCcyFixFloatMtMResetSwapHelper(rate, spotFx,
								settlementDays, paymentCalendar, paymentConvention, tenor,
								fixedCurrency, fixedFrequency, fixedConvention, fixedDayCount,
								index, floatDiscount, spread, endOfMonth, resetsOnFloatLeg));
				quoteName_ = quoteId(properties->getSystemProperty("Rate"));
		}

}
