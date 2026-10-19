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

#ifdef HAVE_CONFIG_H
#include <qlo/config.hpp>
#endif
#include <qlo/qle/instrumentinspectors.hpp>
#include <qle/instruments/averageois.hpp>
#include <qle/instruments/balanceguaranteedswap.hpp>
#include <qle/instruments/bondfuture.hpp>
#include <qle/instruments/bondoption.hpp>
#include <qle/instruments/bondrepo.hpp>
#include <qle/instruments/bondtotalreturnswap.hpp>
#include <qle/instruments/brlcdiswap.hpp>
#include <qle/instruments/callablebond.hpp>
#include <qle/instruments/cashsettledamericanoption.hpp>
#include <qle/instruments/cashsettledeuropeanoption.hpp>
#include <qle/instruments/cdsoption.hpp>
#include <qle/instruments/commodityforward.hpp>
#include <qle/instruments/convertiblebond.hpp>
#include <qle/instruments/crossccybasismtmresetswap.hpp>
#include <qle/instruments/crossccybasisswap.hpp>
#include <qle/instruments/crossccyfixfloatmtmresetswap.hpp>
#include <qle/instruments/crossccyfixfloatswap.hpp>
#include <qle/instruments/crossccyswap.hpp>
#include <qle/instruments/currencyswap.hpp>
#include <qle/instruments/deposit.hpp>
#include <qle/instruments/equityforward.hpp>
#include <qle/instruments/fixedbmaswap.hpp>
#include <qle/instruments/flexiswap.hpp>
#include <qle/instruments/forwardbond.hpp>
#include <qle/instruments/fxforward.hpp>
#include <qle/instruments/genericswaption.hpp>
#include <qle/instruments/indexcdsoption.hpp>
#include <qle/instruments/moneymarketfuture.hpp>
#include <qle/instruments/multilegoption.hpp>
#include <qle/instruments/outperformanceoption.hpp>
#include <qle/instruments/pairwisevarianceswap.hpp>
#include <qle/instruments/payment.hpp>
#include <qle/instruments/rebatedexercise.hpp>
#include <qle/instruments/riskparticipationagreement.hpp>
#include <qle/instruments/subperiodsswap.hpp>
#include <qle/instruments/tenorbasisswap.hpp>
#include <qle/instruments/varianceswap.hpp>

#include <sstream>

namespace QuantLibAddin {

		namespace {
				template <class T, class S>
				boost::shared_ptr<T> qleCast(const boost::shared_ptr<S>& p, const char* what) {
						boost::shared_ptr<T> r = boost::dynamic_pointer_cast<T>(p);
						QL_REQUIRE(r, "object is not a " << what);
						return r;
				}
				template <class E>
				std::string qleToString(const E& e) {
						std::ostringstream s;
						s << e;
						return s.str();
				}
				std::vector<std::string> qleCodes(const std::vector<QuantLib::Currency>& c) {
						std::vector<std::string> r;
						for (const auto& x : c) r.push_back(x.code());
						return r;
				}
		}

		std::vector<QuantLib::Real> qleAverageOISNominals(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::AverageOIS>(obj, "AverageOIS")->nominals();
		}

		std::vector<QuantLib::Real> qleAverageOISFixedRates(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::AverageOIS>(obj, "AverageOIS")->fixedRates();
		}

		QuantLib::DayCounter qleAverageOISFixedDayCounter(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::AverageOIS>(obj, "AverageOIS")->fixedDayCounter();
		}

		long qleAverageOISRateCutoff(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::AverageOIS>(obj, "AverageOIS")->rateCutoff();
		}

		QuantLib::Real qleAverageOISOnSpread(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::AverageOIS>(obj, "AverageOIS")->onSpread();
		}

		std::vector<QuantLib::Real> qleAverageOISOnSpreads(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::AverageOIS>(obj, "AverageOIS")->onSpreads();
		}

		QuantLib::Real qleAverageOISOnGearing(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::AverageOIS>(obj, "AverageOIS")->onGearing();
		}

		std::vector<QuantLib::Real> qleAverageOISOnGearings(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::AverageOIS>(obj, "AverageOIS")->onGearings();
		}

		QuantLib::DayCounter qleAverageOISOnDayCounter(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::AverageOIS>(obj, "AverageOIS")->onDayCounter();
		}

		QuantLib::Real qleAverageOISFixedLegBPS(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::AverageOIS>(obj, "AverageOIS")->fixedLegBPS();
		}

		QuantLib::Real qleAverageOISFixedLegNPV(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::AverageOIS>(obj, "AverageOIS")->fixedLegNPV();
		}

		QuantLib::Real qleAverageOISFairRate(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::AverageOIS>(obj, "AverageOIS")->fairRate();
		}

		QuantLib::Real qleAverageOISOvernightLegBPS(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::AverageOIS>(obj, "AverageOIS")->overnightLegBPS();
		}

		QuantLib::Real qleAverageOISOvernightLegNPV(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::AverageOIS>(obj, "AverageOIS")->overnightLegNPV();
		}

		QuantLib::Real qleAverageOISFairSpread(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::AverageOIS>(obj, "AverageOIS")->fairSpread();
		}

		QuantLib::Real qleBRLCdiSwapFixedLegBPS(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::BRLCdiSwap>(obj, "BRLCdiSwap")->fixedLegBPS();
		}

		QuantLib::Real qleBRLCdiSwapFairRate(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::BRLCdiSwap>(obj, "BRLCdiSwap")->fairRate();
		}

		std::string qleBalanceGuaranteedSwapType(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleToString(qleCast<QuantExt::BalanceGuaranteedSwap>(obj, "BalanceGuaranteedSwap")->type());
		}

		long qleBalanceGuaranteedSwapReferencedTranche(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::BalanceGuaranteedSwap>(obj, "BalanceGuaranteedSwap")->referencedTranche();
		}

		std::vector<QuantLib::Real> qleBalanceGuaranteedSwapFixedRate(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::BalanceGuaranteedSwap>(obj, "BalanceGuaranteedSwap")->fixedRate();
		}

		QuantLib::DayCounter qleBalanceGuaranteedSwapFixedDayCount(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::BalanceGuaranteedSwap>(obj, "BalanceGuaranteedSwap")->fixedDayCount();
		}

		std::vector<QuantLib::Real> qleBalanceGuaranteedSwapGearing(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::BalanceGuaranteedSwap>(obj, "BalanceGuaranteedSwap")->gearing();
		}

		std::vector<QuantLib::Real> qleBalanceGuaranteedSwapSpread(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::BalanceGuaranteedSwap>(obj, "BalanceGuaranteedSwap")->spread();
		}

		std::vector<QuantLib::Real> qleBalanceGuaranteedSwapCappedRate(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::BalanceGuaranteedSwap>(obj, "BalanceGuaranteedSwap")->cappedRate();
		}

		std::vector<QuantLib::Real> qleBalanceGuaranteedSwapFlooredRate(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::BalanceGuaranteedSwap>(obj, "BalanceGuaranteedSwap")->flooredRate();
		}

		QuantLib::DayCounter qleBalanceGuaranteedSwapFloatingDayCount(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::BalanceGuaranteedSwap>(obj, "BalanceGuaranteedSwap")->floatingDayCount();
		}

		QuantLib::BusinessDayConvention qleBalanceGuaranteedSwapPaymentConvention(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::BalanceGuaranteedSwap>(obj, "BalanceGuaranteedSwap")->paymentConvention();
		}

		bool qleBondRepoCashLegPays(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::BondRepo>(obj, "BondRepo")->cashLegPays();
		}

		bool qleBondTRSPayTotalReturnLeg(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::BondTRS>(obj, "BondTRS")->payTotalReturnLeg();
		}

		bool qleBondTRSPayBondCashFlowsImmediately(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::BondTRS>(obj, "BondTRS")->payBondCashFlowsImmediately();
		}

		std::vector<QuantLib::Date> qleBondTRSValuationDates(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::BondTRS>(obj, "BondTRS")->valuationDates();
		}

		std::vector<QuantLib::Date> qleBondTRSPaymentDates(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::BondTRS>(obj, "BondTRS")->paymentDates();
		}

		std::vector<QuantLib::Date> qleBondTRSBondCashflowPaymentDates(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::BondTRS>(obj, "BondTRS")->bondCashflowPaymentDates();
		}

		QuantLib::Period qleBondTRSPayLagPeriod(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::BondTRS>(obj, "BondTRS")->payLagPeriod();
		}

		bool qleCallableBondIsPerpetual(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::CallableBond>(obj, "CallableBond")->isPerpetual();
		}

		QuantLib::Date qleCashSettledAmericanOptionPaymentDate(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::CashSettledAmericanOption>(obj, "CashSettledAmericanOption")->paymentDate();
		}

		bool qleCashSettledAmericanOptionAutomaticExercise(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::CashSettledAmericanOption>(obj, "CashSettledAmericanOption")->automaticExercise();
		}

		bool qleCashSettledAmericanOptionExercised(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::CashSettledAmericanOption>(obj, "CashSettledAmericanOption")->exercised();
		}

		QuantLib::Real qleCashSettledAmericanOptionPriceAtExercise(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::CashSettledAmericanOption>(obj, "CashSettledAmericanOption")->priceAtExercise();
		}

		QuantLib::Date qleCashSettledEuropeanOptionPaymentDate(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::CashSettledEuropeanOption>(obj, "CashSettledEuropeanOption")->paymentDate();
		}

		bool qleCashSettledEuropeanOptionAutomaticExercise(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::CashSettledEuropeanOption>(obj, "CashSettledEuropeanOption")->automaticExercise();
		}

		bool qleCashSettledEuropeanOptionExercised(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::CashSettledEuropeanOption>(obj, "CashSettledEuropeanOption")->exercised();
		}

		QuantLib::Real qleCashSettledEuropeanOptionPriceAtExercise(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::CashSettledEuropeanOption>(obj, "CashSettledEuropeanOption")->priceAtExercise();
		}

		QuantLib::Real qleCdsOptionAtmRate(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::CdsOption>(obj, "CdsOption")->atmRate();
		}

		QuantLib::Real qleCdsOptionRiskyAnnuity(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::CdsOption>(obj, "CdsOption")->riskyAnnuity();
		}

		QuantLib::Real qleCdsOptionImpliedVolatility(const boost::shared_ptr<QuantLib::Instrument>& obj, QuantLib::Real price, const QuantLib::Handle<QuantLib::YieldTermStructure>& termStructureSwapCurrency, const QuantLib::Handle<QuantLib::YieldTermStructure>& termStructureTradeCollateral, const QuantLib::Handle<QuantLib::DefaultProbabilityTermStructure>& defaultCurve, QuantLib::Real recoveryRate, QuantLib::Real accuracy, QuantLib::Size maxEvaluations, QuantLib::Real minVol, QuantLib::Real maxVol) {
				return qleCast<QuantExt::CdsOption>(obj, "CdsOption")->impliedVolatility(price, termStructureSwapCurrency, termStructureTradeCollateral, defaultCurve, recoveryRate, accuracy, maxEvaluations, minVol, maxVol);
		}

		QuantLib::Currency qleCommodityForwardCurrency(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::CommodityForward>(obj, "CommodityForward")->currency();
		}

		std::string qleCommodityForwardPosition(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleToString(qleCast<QuantExt::CommodityForward>(obj, "CommodityForward")->position());
		}

		QuantLib::Date qleCommodityForwardMaturityDate(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::CommodityForward>(obj, "CommodityForward")->maturityDate();
		}

		bool qleCommodityForwardPhysicallySettled(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::CommodityForward>(obj, "CommodityForward")->physicallySettled();
		}

		QuantLib::Date qleCommodityForwardPaymentDate(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::CommodityForward>(obj, "CommodityForward")->paymentDate();
		}

		QuantLib::Currency qleCommodityForwardPayCcy(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::CommodityForward>(obj, "CommodityForward")->payCcy();
		}

		QuantLib::Date qleCommodityForwardFixingDate(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::CommodityForward>(obj, "CommodityForward")->fixingDate();
		}

		QuantLib::Real qleCrossCcyBasisMtMResetSwapForeignNominal(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::CrossCcyBasisMtMResetSwap>(obj, "CrossCcyBasisMtMResetSwap")->foreignNominal();
		}

		QuantLib::Currency qleCrossCcyBasisMtMResetSwapForeignCurrency(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::CrossCcyBasisMtMResetSwap>(obj, "CrossCcyBasisMtMResetSwap")->foreignCurrency();
		}

		QuantLib::Real qleCrossCcyBasisMtMResetSwapForeignSpread(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::CrossCcyBasisMtMResetSwap>(obj, "CrossCcyBasisMtMResetSwap")->foreignSpread();
		}

		QuantLib::Currency qleCrossCcyBasisMtMResetSwapDomesticCurrency(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::CrossCcyBasisMtMResetSwap>(obj, "CrossCcyBasisMtMResetSwap")->domesticCurrency();
		}

		QuantLib::Real qleCrossCcyBasisMtMResetSwapDomesticSpread(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::CrossCcyBasisMtMResetSwap>(obj, "CrossCcyBasisMtMResetSwap")->domesticSpread();
		}

		QuantLib::Real qleCrossCcyBasisMtMResetSwapFairForeignSpread(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::CrossCcyBasisMtMResetSwap>(obj, "CrossCcyBasisMtMResetSwap")->fairForeignSpread();
		}

		QuantLib::Real qleCrossCcyBasisMtMResetSwapFairDomesticSpread(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::CrossCcyBasisMtMResetSwap>(obj, "CrossCcyBasisMtMResetSwap")->fairDomesticSpread();
		}

		QuantLib::Real qleCrossCcyBasisMtMResetSwapFairSpread(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::CrossCcyBasisMtMResetSwap>(obj, "CrossCcyBasisMtMResetSwap")->fairSpread();
		}

		QuantLib::Real qleCrossCcyBasisSwapPayNominal(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::CrossCcyBasisSwap>(obj, "CrossCcyBasisSwap")->payNominal();
		}

		QuantLib::Currency qleCrossCcyBasisSwapPayCurrency(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::CrossCcyBasisSwap>(obj, "CrossCcyBasisSwap")->payCurrency();
		}

		QuantLib::Real qleCrossCcyBasisSwapPaySpread(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::CrossCcyBasisSwap>(obj, "CrossCcyBasisSwap")->paySpread();
		}

		QuantLib::Real qleCrossCcyBasisSwapPayGearing(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::CrossCcyBasisSwap>(obj, "CrossCcyBasisSwap")->payGearing();
		}

		QuantLib::Real qleCrossCcyBasisSwapRecNominal(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::CrossCcyBasisSwap>(obj, "CrossCcyBasisSwap")->recNominal();
		}

		QuantLib::Currency qleCrossCcyBasisSwapRecCurrency(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::CrossCcyBasisSwap>(obj, "CrossCcyBasisSwap")->recCurrency();
		}

		QuantLib::Real qleCrossCcyBasisSwapRecSpread(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::CrossCcyBasisSwap>(obj, "CrossCcyBasisSwap")->recSpread();
		}

		QuantLib::Real qleCrossCcyBasisSwapRecGearing(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::CrossCcyBasisSwap>(obj, "CrossCcyBasisSwap")->recGearing();
		}

		QuantLib::Real qleCrossCcyBasisSwapFairPaySpread(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::CrossCcyBasisSwap>(obj, "CrossCcyBasisSwap")->fairPaySpread();
		}

		QuantLib::Real qleCrossCcyBasisSwapFairRecSpread(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::CrossCcyBasisSwap>(obj, "CrossCcyBasisSwap")->fairRecSpread();
		}

		QuantLib::Real qleCrossCcyFixFloatMtMResetSwapNominal(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::CrossCcyFixFloatMtMResetSwap>(obj, "CrossCcyFixFloatMtMResetSwap")->nominal();
		}

		QuantLib::Currency qleCrossCcyFixFloatMtMResetSwapFixedCurrency(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::CrossCcyFixFloatMtMResetSwap>(obj, "CrossCcyFixFloatMtMResetSwap")->fixedCurrency();
		}

		QuantLib::Real qleCrossCcyFixFloatMtMResetSwapFixedRate(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::CrossCcyFixFloatMtMResetSwap>(obj, "CrossCcyFixFloatMtMResetSwap")->fixedRate();
		}

		QuantLib::DayCounter qleCrossCcyFixFloatMtMResetSwapFixedDayCount(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::CrossCcyFixFloatMtMResetSwap>(obj, "CrossCcyFixFloatMtMResetSwap")->fixedDayCount();
		}

		QuantLib::BusinessDayConvention qleCrossCcyFixFloatMtMResetSwapFixedPaymentBdc(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::CrossCcyFixFloatMtMResetSwap>(obj, "CrossCcyFixFloatMtMResetSwap")->fixedPaymentBdc();
		}

		long qleCrossCcyFixFloatMtMResetSwapFixedPaymentLag(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::CrossCcyFixFloatMtMResetSwap>(obj, "CrossCcyFixFloatMtMResetSwap")->fixedPaymentLag();
		}

		QuantLib::Calendar qleCrossCcyFixFloatMtMResetSwapFixedPaymentCalendar(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::CrossCcyFixFloatMtMResetSwap>(obj, "CrossCcyFixFloatMtMResetSwap")->fixedPaymentCalendar();
		}

		QuantLib::Currency qleCrossCcyFixFloatMtMResetSwapFloatCurrency(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::CrossCcyFixFloatMtMResetSwap>(obj, "CrossCcyFixFloatMtMResetSwap")->floatCurrency();
		}

		QuantLib::Real qleCrossCcyFixFloatMtMResetSwapFloatSpread(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::CrossCcyFixFloatMtMResetSwap>(obj, "CrossCcyFixFloatMtMResetSwap")->floatSpread();
		}

		QuantLib::Real qleCrossCcyFixFloatMtMResetSwapFairFixedRate(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::CrossCcyFixFloatMtMResetSwap>(obj, "CrossCcyFixFloatMtMResetSwap")->fairFixedRate();
		}

		QuantLib::Real qleCrossCcyFixFloatMtMResetSwapFairSpread(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::CrossCcyFixFloatMtMResetSwap>(obj, "CrossCcyFixFloatMtMResetSwap")->fairSpread();
		}

		QuantLib::Real qleCrossCcyFixFloatSwapFixedNominal(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::CrossCcyFixFloatSwap>(obj, "CrossCcyFixFloatSwap")->fixedNominal();
		}

		QuantLib::Currency qleCrossCcyFixFloatSwapFixedCurrency(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::CrossCcyFixFloatSwap>(obj, "CrossCcyFixFloatSwap")->fixedCurrency();
		}

		QuantLib::Real qleCrossCcyFixFloatSwapFixedRate(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::CrossCcyFixFloatSwap>(obj, "CrossCcyFixFloatSwap")->fixedRate();
		}

		QuantLib::DayCounter qleCrossCcyFixFloatSwapFixedDayCount(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::CrossCcyFixFloatSwap>(obj, "CrossCcyFixFloatSwap")->fixedDayCount();
		}

		QuantLib::BusinessDayConvention qleCrossCcyFixFloatSwapFixedPaymentBdc(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::CrossCcyFixFloatSwap>(obj, "CrossCcyFixFloatSwap")->fixedPaymentBdc();
		}

		long qleCrossCcyFixFloatSwapFixedPaymentLag(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::CrossCcyFixFloatSwap>(obj, "CrossCcyFixFloatSwap")->fixedPaymentLag();
		}

		QuantLib::Calendar qleCrossCcyFixFloatSwapFixedPaymentCalendar(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::CrossCcyFixFloatSwap>(obj, "CrossCcyFixFloatSwap")->fixedPaymentCalendar();
		}

		QuantLib::Real qleCrossCcyFixFloatSwapFloatNominal(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::CrossCcyFixFloatSwap>(obj, "CrossCcyFixFloatSwap")->floatNominal();
		}

		QuantLib::Currency qleCrossCcyFixFloatSwapFloatCurrency(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::CrossCcyFixFloatSwap>(obj, "CrossCcyFixFloatSwap")->floatCurrency();
		}

		QuantLib::Real qleCrossCcyFixFloatSwapFloatSpread(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::CrossCcyFixFloatSwap>(obj, "CrossCcyFixFloatSwap")->floatSpread();
		}

		QuantLib::BusinessDayConvention qleCrossCcyFixFloatSwapFloatPaymentBdc(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::CrossCcyFixFloatSwap>(obj, "CrossCcyFixFloatSwap")->floatPaymentBdc();
		}

		long qleCrossCcyFixFloatSwapFloatPaymentLag(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::CrossCcyFixFloatSwap>(obj, "CrossCcyFixFloatSwap")->floatPaymentLag();
		}

		QuantLib::Calendar qleCrossCcyFixFloatSwapFloatPaymentCalendar(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::CrossCcyFixFloatSwap>(obj, "CrossCcyFixFloatSwap")->floatPaymentCalendar();
		}

		QuantLib::Real qleCrossCcyFixFloatSwapFairFixedRate(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::CrossCcyFixFloatSwap>(obj, "CrossCcyFixFloatSwap")->fairFixedRate();
		}

		QuantLib::Real qleCrossCcyFixFloatSwapFairSpread(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::CrossCcyFixFloatSwap>(obj, "CrossCcyFixFloatSwap")->fairSpread();
		}

		QuantLib::Currency qleCrossCcySwapLegCurrency(const boost::shared_ptr<QuantLib::Instrument>& obj, QuantLib::Size j) {
				return qleCast<QuantExt::CrossCcySwap>(obj, "CrossCcySwap")->legCurrency(j);
		}

		QuantLib::Real qleCrossCcySwapInCcyLegBPS(const boost::shared_ptr<QuantLib::Instrument>& obj, QuantLib::Size j) {
				return qleCast<QuantExt::CrossCcySwap>(obj, "CrossCcySwap")->inCcyLegBPS(j);
		}

		QuantLib::Real qleCrossCcySwapInCcyLegNPV(const boost::shared_ptr<QuantLib::Instrument>& obj, QuantLib::Size j) {
				return qleCast<QuantExt::CrossCcySwap>(obj, "CrossCcySwap")->inCcyLegNPV(j);
		}

		QuantLib::Real qleCrossCcySwapNpvDateDiscounts(const boost::shared_ptr<QuantLib::Instrument>& obj, QuantLib::Size j) {
				return qleCast<QuantExt::CrossCcySwap>(obj, "CrossCcySwap")->npvDateDiscounts(j);
		}

		QuantLib::Date qleCurrencySwapStartDate(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::CurrencySwap>(obj, "CurrencySwap")->startDate();
		}

		QuantLib::Date qleCurrencySwapMaturityDate(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::CurrencySwap>(obj, "CurrencySwap")->maturityDate();
		}

		QuantLib::Real qleCurrencySwapLegBPS(const boost::shared_ptr<QuantLib::Instrument>& obj, QuantLib::Size j) {
				return qleCast<QuantExt::CurrencySwap>(obj, "CurrencySwap")->legBPS(j);
		}

		QuantLib::Real qleCurrencySwapInCcyLegBPS(const boost::shared_ptr<QuantLib::Instrument>& obj, QuantLib::Size j) {
				return qleCast<QuantExt::CurrencySwap>(obj, "CurrencySwap")->inCcyLegBPS(j);
		}

		QuantLib::Real qleCurrencySwapStartDiscounts(const boost::shared_ptr<QuantLib::Instrument>& obj, QuantLib::Size j) {
				return qleCast<QuantExt::CurrencySwap>(obj, "CurrencySwap")->startDiscounts(j);
		}

		QuantLib::Real qleCurrencySwapEndDiscounts(const boost::shared_ptr<QuantLib::Instrument>& obj, QuantLib::Size j) {
				return qleCast<QuantExt::CurrencySwap>(obj, "CurrencySwap")->endDiscounts(j);
		}

		QuantLib::Real qleCurrencySwapNpvDateDiscount(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::CurrencySwap>(obj, "CurrencySwap")->npvDateDiscount();
		}

		std::vector<std::string> qleCurrencySwapCurrencies(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCodes(qleCast<QuantExt::CurrencySwap>(obj, "CurrencySwap")->currencies());
		}

		QuantLib::Real qleDepositFairRate(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::Deposit>(obj, "Deposit")->fairRate();
		}

		std::string qleEquityForwardName(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::EquityForward>(obj, "EquityForward")->name();
		}

		QuantLib::Currency qleEquityForwardCurrency(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::EquityForward>(obj, "EquityForward")->currency();
		}

		std::string qleEquityForwardLongShort(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleToString(qleCast<QuantExt::EquityForward>(obj, "EquityForward")->longShort());
		}

		QuantLib::Date qleEquityForwardMaturityDate(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::EquityForward>(obj, "EquityForward")->maturityDate();
		}

		QuantLib::Date qleEquityForwardPayDate(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::EquityForward>(obj, "EquityForward")->payDate();
		}

		QuantLib::Real qleFixedBMASwapFixedRate(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::FixedBMASwap>(obj, "FixedBMASwap")->fixedRate();
		}

		QuantLib::Real qleFixedBMASwapNominal(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::FixedBMASwap>(obj, "FixedBMASwap")->nominal();
		}

		QuantLib::Real qleFixedBMASwapFixedLegBPS(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::FixedBMASwap>(obj, "FixedBMASwap")->fixedLegBPS();
		}

		QuantLib::Real qleFixedBMASwapFixedLegNPV(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::FixedBMASwap>(obj, "FixedBMASwap")->fixedLegNPV();
		}

		QuantLib::Real qleFixedBMASwapFairRate(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::FixedBMASwap>(obj, "FixedBMASwap")->fairRate();
		}

		QuantLib::Real qleFixedBMASwapBmaLegBPS(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::FixedBMASwap>(obj, "FixedBMASwap")->bmaLegBPS();
		}

		QuantLib::Real qleFixedBMASwapBmaLegNPV(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::FixedBMASwap>(obj, "FixedBMASwap")->bmaLegNPV();
		}

		std::string qleFlexiSwapType(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleToString(qleCast<QuantExt::FlexiSwap>(obj, "FlexiSwap")->type());
		}

		std::vector<QuantLib::Real> qleFlexiSwapFixedNominal(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::FlexiSwap>(obj, "FlexiSwap")->fixedNominal();
		}

		std::vector<QuantLib::Real> qleFlexiSwapFloatingNominal(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::FlexiSwap>(obj, "FlexiSwap")->floatingNominal();
		}

		std::vector<QuantLib::Real> qleFlexiSwapFixedRate(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::FlexiSwap>(obj, "FlexiSwap")->fixedRate();
		}

		QuantLib::DayCounter qleFlexiSwapFixedDayCount(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::FlexiSwap>(obj, "FlexiSwap")->fixedDayCount();
		}

		std::vector<QuantLib::Real> qleFlexiSwapGearing(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::FlexiSwap>(obj, "FlexiSwap")->gearing();
		}

		std::vector<QuantLib::Real> qleFlexiSwapSpread(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::FlexiSwap>(obj, "FlexiSwap")->spread();
		}

		std::vector<QuantLib::Real> qleFlexiSwapCappedRate(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::FlexiSwap>(obj, "FlexiSwap")->cappedRate();
		}

		std::vector<QuantLib::Real> qleFlexiSwapFlooredRate(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::FlexiSwap>(obj, "FlexiSwap")->flooredRate();
		}

		QuantLib::DayCounter qleFlexiSwapFloatingDayCount(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::FlexiSwap>(obj, "FlexiSwap")->floatingDayCount();
		}

		std::string qleFlexiSwapOptionPosition(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleToString(qleCast<QuantExt::FlexiSwap>(obj, "FlexiSwap")->optionPosition());
		}

		std::vector<bool> qleFlexiSwapNotionalCanBeDecreased(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::FlexiSwap>(obj, "FlexiSwap")->notionalCanBeDecreased();
		}

		QuantLib::BusinessDayConvention qleFlexiSwapPaymentConvention(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::FlexiSwap>(obj, "FlexiSwap")->paymentConvention();
		}

		QuantLib::Real qleFlexiSwapUnderlyingValue(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::FlexiSwap>(obj, "FlexiSwap")->underlyingValue();
		}

		QuantLib::Real qleFxForwardFairForwardRate(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::FxForward>(obj, "FxForward")->fairForwardRate().rate();
		}

		QuantLib::Currency qleFxForwardCurrency1(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::FxForward>(obj, "FxForward")->currency1();
		}

		QuantLib::Currency qleFxForwardCurrency2(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::FxForward>(obj, "FxForward")->currency2();
		}

		QuantLib::Date qleFxForwardMaturityDate(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::FxForward>(obj, "FxForward")->maturityDate();
		}

		QuantLib::Date qleFxForwardPayDate(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::FxForward>(obj, "FxForward")->payDate();
		}

		QuantLib::Currency qleFxForwardPayCcy(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::FxForward>(obj, "FxForward")->payCcy();
		}

		bool qleFxForwardPayCurrency1(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::FxForward>(obj, "FxForward")->payCurrency1();
		}

		std::string qleGenericSwaptionSettlementType(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleToString(qleCast<QuantExt::GenericSwaption>(obj, "GenericSwaption")->settlementType());
		}

		std::string qleGenericSwaptionSettlementMethod(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleToString(qleCast<QuantExt::GenericSwaption>(obj, "GenericSwaption")->settlementMethod());
		}

		QuantLib::Real qleGenericSwaptionUnderlyingValue(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::GenericSwaption>(obj, "GenericSwaption")->underlyingValue();
		}

		QuantLib::Real qleIndexCdsOptionAtmRate(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::IndexCdsOption>(obj, "IndexCdsOption")->atmRate();
		}

		QuantLib::Real qleIndexCdsOptionRiskyAnnuity(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::IndexCdsOption>(obj, "IndexCdsOption")->riskyAnnuity();
		}

		QuantLib::Real qleIndexCdsOptionFepAdjustedForwardPrice(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::IndexCdsOption>(obj, "IndexCdsOption")->fepAdjustedForwardPrice();
		}

		QuantLib::Real qleIndexCdsOptionFepAdjustedForwardSpread(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::IndexCdsOption>(obj, "IndexCdsOption")->fepAdjustedForwardSpread();
		}

		QuantLib::Real qleIndexCdsOptionImpliedVolatility(const boost::shared_ptr<QuantLib::Instrument>& obj, QuantLib::Real price, const QuantLib::Handle<QuantLib::YieldTermStructure>& termStructureSwapCurrency, const QuantLib::Handle<QuantLib::YieldTermStructure>& termStructureTradeCollateral, const QuantLib::Handle<QuantLib::DefaultProbabilityTermStructure>& dpts, QuantLib::Real recoveryRate, QuantLib::Real accuracy, QuantLib::Size maxEvaluations, QuantLib::Real minVol, QuantLib::Real maxVol) {
				return qleCast<QuantExt::IndexCdsOption>(obj, "IndexCdsOption")->impliedVolatility(price, termStructureSwapCurrency, termStructureTradeCollateral, dpts, recoveryRate, accuracy, maxEvaluations, minVol, maxVol);
		}

		QuantLib::Real qleMoneyMarketFutureConvexityAdjustment(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::MoneyMarketFuture>(obj, "MoneyMarketFuture")->convexityAdjustment();
		}

		std::vector<bool> qleMultiLegOptionPayer(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::MultiLegOption>(obj, "MultiLegOption")->payer();
		}

		std::vector<std::string> qleMultiLegOptionCurrency(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCodes(qleCast<QuantExt::MultiLegOption>(obj, "MultiLegOption")->currency());
		}

		std::string qleMultiLegOptionSettlementType(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleToString(qleCast<QuantExt::MultiLegOption>(obj, "MultiLegOption")->settlementType());
		}

		std::string qleMultiLegOptionSettlementMethod(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleToString(qleCast<QuantExt::MultiLegOption>(obj, "MultiLegOption")->settlementMethod());
		}

		std::vector<QuantLib::Date> qleMultiLegOptionSettlementDates(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::MultiLegOption>(obj, "MultiLegOption")->settlementDates();
		}

		QuantLib::Real qleMultiLegOptionUnderlyingNpv(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::MultiLegOption>(obj, "MultiLegOption")->underlyingNpv();
		}

		std::string qleOutperformanceOptionOptionType(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleToString(qleCast<QuantExt::OutperformanceOption>(obj, "OutperformanceOption")->optionType());
		}

		QuantLib::Real qleOutperformanceOptionKnockInPrice(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::OutperformanceOption>(obj, "OutperformanceOption")->knockInPrice();
		}

		QuantLib::Real qleOutperformanceOptionKnockOutPrice(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::OutperformanceOption>(obj, "OutperformanceOption")->knockOutPrice();
		}

		std::string qlePairwiseVarianceSwapPosition(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleToString(qleCast<QuantExt::PairwiseVarianceSwap>(obj, "PairwiseVarianceSwap")->position());
		}

		QuantLib::Real qlePairwiseVarianceSwapNotional1(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::PairwiseVarianceSwap>(obj, "PairwiseVarianceSwap")->notional1();
		}

		QuantLib::Real qlePairwiseVarianceSwapNotional2(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::PairwiseVarianceSwap>(obj, "PairwiseVarianceSwap")->notional2();
		}

		QuantLib::Real qlePairwiseVarianceSwapBasketNotional(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::PairwiseVarianceSwap>(obj, "PairwiseVarianceSwap")->basketNotional();
		}

		QuantLib::Real qlePairwiseVarianceSwapCap(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::PairwiseVarianceSwap>(obj, "PairwiseVarianceSwap")->cap();
		}

		QuantLib::Real qlePairwiseVarianceSwapFloor(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::PairwiseVarianceSwap>(obj, "PairwiseVarianceSwap")->floor();
		}

		QuantLib::Real qlePairwiseVarianceSwapPayoffLimit(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::PairwiseVarianceSwap>(obj, "PairwiseVarianceSwap")->payoffLimit();
		}

		long qlePairwiseVarianceSwapAccrualLag(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::PairwiseVarianceSwap>(obj, "PairwiseVarianceSwap")->accrualLag();
		}

		QuantLib::Date qlePairwiseVarianceSwapSettlementDate(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::PairwiseVarianceSwap>(obj, "PairwiseVarianceSwap")->settlementDate();
		}

		QuantLib::Real qlePairwiseVarianceSwapVariance1(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::PairwiseVarianceSwap>(obj, "PairwiseVarianceSwap")->variance1();
		}

		QuantLib::Real qlePairwiseVarianceSwapVariance2(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::PairwiseVarianceSwap>(obj, "PairwiseVarianceSwap")->variance2();
		}

		QuantLib::Real qlePairwiseVarianceSwapBasketVariance(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::PairwiseVarianceSwap>(obj, "PairwiseVarianceSwap")->basketVariance();
		}

		QuantLib::Currency qlePaymentCurrency(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::Payment>(obj, "Payment")->currency();
		}

		QuantLib::Period qleRebatedExerciseRebateSettlementPeriod(const boost::shared_ptr<QuantLib::Exercise>& obj) {
				return qleCast<QuantExt::RebatedExercise>(obj, "RebatedExercise")->rebateSettlementPeriod();
		}

		QuantLib::Calendar qleRebatedExerciseRebatePaymentCalendar(const boost::shared_ptr<QuantLib::Exercise>& obj) {
				return qleCast<QuantExt::RebatedExercise>(obj, "RebatedExercise")->rebatePaymentCalendar();
		}

		QuantLib::BusinessDayConvention qleRebatedExerciseRebatePaymentConvention(const boost::shared_ptr<QuantLib::Exercise>& obj) {
				return qleCast<QuantExt::RebatedExercise>(obj, "RebatedExercise")->rebatePaymentConvention();
		}

		QuantLib::Currency qleRebatedExerciseRebateCurrency(const boost::shared_ptr<QuantLib::Exercise>& obj, QuantLib::Size no) {
				return qleCast<QuantExt::RebatedExercise>(obj, "RebatedExercise")->rebateCurrency(no);
		}

		std::vector<std::string> qleRebatedExerciseRebateCurrencies(const boost::shared_ptr<QuantLib::Exercise>& obj) {
				return qleCodes(qleCast<QuantExt::RebatedExercise>(obj, "RebatedExercise")->rebateCurrencies());
		}

		QuantLib::Date qleRebatedExerciseExerciseDate(const boost::shared_ptr<QuantLib::Exercise>& obj, QuantLib::Size index) {
				return qleCast<QuantExt::RebatedExercise>(obj, "RebatedExercise")->exerciseDate(index);
		}

		std::vector<bool> qleRiskParticipationAgreementUnderlyingPayer(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::RiskParticipationAgreement>(obj, "RiskParticipationAgreement")->underlyingPayer();
		}

		std::vector<std::string> qleRiskParticipationAgreementUnderlyingCcys(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::RiskParticipationAgreement>(obj, "RiskParticipationAgreement")->underlyingCcys();
		}

		bool qleRiskParticipationAgreementProtectionFeePayer(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::RiskParticipationAgreement>(obj, "RiskParticipationAgreement")->protectionFeePayer();
		}

		std::vector<std::string> qleRiskParticipationAgreementProtectionFeeCcys(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::RiskParticipationAgreement>(obj, "RiskParticipationAgreement")->protectionFeeCcys();
		}

		QuantLib::Real qleRiskParticipationAgreementParticipationRate(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::RiskParticipationAgreement>(obj, "RiskParticipationAgreement")->participationRate();
		}

		QuantLib::Date qleRiskParticipationAgreementProtectionStart(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::RiskParticipationAgreement>(obj, "RiskParticipationAgreement")->protectionStart();
		}

		QuantLib::Date qleRiskParticipationAgreementProtectionEnd(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::RiskParticipationAgreement>(obj, "RiskParticipationAgreement")->protectionEnd();
		}

		bool qleRiskParticipationAgreementSettlesAccrual(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::RiskParticipationAgreement>(obj, "RiskParticipationAgreement")->settlesAccrual();
		}

		QuantLib::Real qleRiskParticipationAgreementFixedRecoveryRate(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::RiskParticipationAgreement>(obj, "RiskParticipationAgreement")->fixedRecoveryRate();
		}

		bool qleRiskParticipationAgreementNakedOption(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::RiskParticipationAgreement>(obj, "RiskParticipationAgreement")->nakedOption();
		}

		QuantLib::Real qleSubPeriodsSwapNominal(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::SubPeriodsSwap>(obj, "SubPeriodsSwap")->nominal();
		}

		bool qleSubPeriodsSwapIsPayer(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::SubPeriodsSwap>(obj, "SubPeriodsSwap")->isPayer();
		}

		QuantLib::Real qleSubPeriodsSwapFixedRate(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::SubPeriodsSwap>(obj, "SubPeriodsSwap")->fixedRate();
		}

		QuantLib::Period qleSubPeriodsSwapFloatPayTenor(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::SubPeriodsSwap>(obj, "SubPeriodsSwap")->floatPayTenor();
		}

		QuantLib::Real qleSubPeriodsSwapFairRate(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::SubPeriodsSwap>(obj, "SubPeriodsSwap")->fairRate();
		}

		QuantLib::Real qleSubPeriodsSwapFixedLegBPS(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::SubPeriodsSwap>(obj, "SubPeriodsSwap")->fixedLegBPS();
		}

		QuantLib::Real qleSubPeriodsSwapFixedLegNPV(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::SubPeriodsSwap>(obj, "SubPeriodsSwap")->fixedLegNPV();
		}

		QuantLib::Real qleSubPeriodsSwapFloatLegBPS(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::SubPeriodsSwap>(obj, "SubPeriodsSwap")->floatLegBPS();
		}

		QuantLib::Real qleSubPeriodsSwapFloatLegNPV(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::SubPeriodsSwap>(obj, "SubPeriodsSwap")->floatLegNPV();
		}

		QuantLib::Real qleTenorBasisSwapNominal(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::TenorBasisSwap>(obj, "TenorBasisSwap")->nominal();
		}

		std::vector<QuantLib::Real> qleTenorBasisSwapNominals(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::TenorBasisSwap>(obj, "TenorBasisSwap")->nominals();
		}

		QuantLib::Real qleTenorBasisSwapPaySpread(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::TenorBasisSwap>(obj, "TenorBasisSwap")->paySpread();
		}

		QuantLib::Real qleTenorBasisSwapRecSpread(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::TenorBasisSwap>(obj, "TenorBasisSwap")->recSpread();
		}

		QuantLib::Period qleTenorBasisSwapRecFrequency(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::TenorBasisSwap>(obj, "TenorBasisSwap")->recFrequency();
		}

		QuantLib::Period qleTenorBasisSwapPayFrequency(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::TenorBasisSwap>(obj, "TenorBasisSwap")->payFrequency();
		}

		bool qleTenorBasisSwapIncludeSpread(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::TenorBasisSwap>(obj, "TenorBasisSwap")->includeSpread();
		}

		bool qleTenorBasisSwapSpreadOnRec(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::TenorBasisSwap>(obj, "TenorBasisSwap")->spreadOnRec();
		}

		QuantLib::Real qleTenorBasisSwapPayLegBPS(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::TenorBasisSwap>(obj, "TenorBasisSwap")->payLegBPS();
		}

		QuantLib::Real qleTenorBasisSwapPayLegNPV(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::TenorBasisSwap>(obj, "TenorBasisSwap")->payLegNPV();
		}

		QuantLib::Real qleTenorBasisSwapFairPayLegSpread(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::TenorBasisSwap>(obj, "TenorBasisSwap")->fairPayLegSpread();
		}

		QuantLib::Real qleTenorBasisSwapRecLegBPS(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::TenorBasisSwap>(obj, "TenorBasisSwap")->recLegBPS();
		}

		QuantLib::Real qleTenorBasisSwapRecLegNPV(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::TenorBasisSwap>(obj, "TenorBasisSwap")->recLegNPV();
		}

		QuantLib::Real qleTenorBasisSwapFairRecLegSpread(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::TenorBasisSwap>(obj, "TenorBasisSwap")->fairRecLegSpread();
		}

		QuantLib::Calendar qleVarianceSwap2Calendar(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::VarianceSwap2>(obj, "VarianceSwap2")->calendar();
		}

		bool qleVarianceSwap2AddPastDividends(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::VarianceSwap2>(obj, "VarianceSwap2")->addPastDividends();
		}

		QuantLib::Real qleVarianceSwap2Cap(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::VarianceSwap2>(obj, "VarianceSwap2")->cap();
		}

		QuantLib::Real qleVarianceSwap2Floor(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::VarianceSwap2>(obj, "VarianceSwap2")->floor();
		}

		bool qleVarianceSwap2NakedOption(const boost::shared_ptr<QuantLib::Instrument>& obj) {
				return qleCast<QuantExt::VarianceSwap2>(obj, "VarianceSwap2")->nakedOption();
		}

}
