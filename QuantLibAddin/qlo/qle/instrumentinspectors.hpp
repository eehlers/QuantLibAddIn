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

#ifndef qla_qle_instrumentinspectors_hpp
#define qla_qle_instrumentinspectors_hpp

#include <ql/handle.hpp>
#include <ql/instrument.hpp>
#include <ql/exercise.hpp>
#include <ql/time/date.hpp>
#include <ql/time/period.hpp>
#include <ql/time/calendar.hpp>
#include <ql/time/daycounter.hpp>
#include <ql/currency.hpp>
#include <ql/termstructures/yieldtermstructure.hpp>
#include <ql/termstructures/defaulttermstructure.hpp>
#include <boost/shared_ptr.hpp>
#include <string>
#include <vector>

namespace QuantLibAddin {

		std::vector<QuantLib::Real> qleAverageOISNominals(const boost::shared_ptr<QuantLib::Instrument>& obj);
		std::vector<QuantLib::Real> qleAverageOISFixedRates(const boost::shared_ptr<QuantLib::Instrument>& obj);
		QuantLib::DayCounter qleAverageOISFixedDayCounter(const boost::shared_ptr<QuantLib::Instrument>& obj);
		long qleAverageOISRateCutoff(const boost::shared_ptr<QuantLib::Instrument>& obj);
		QuantLib::Real qleAverageOISOnSpread(const boost::shared_ptr<QuantLib::Instrument>& obj);
		std::vector<QuantLib::Real> qleAverageOISOnSpreads(const boost::shared_ptr<QuantLib::Instrument>& obj);
		QuantLib::Real qleAverageOISOnGearing(const boost::shared_ptr<QuantLib::Instrument>& obj);
		std::vector<QuantLib::Real> qleAverageOISOnGearings(const boost::shared_ptr<QuantLib::Instrument>& obj);
		QuantLib::DayCounter qleAverageOISOnDayCounter(const boost::shared_ptr<QuantLib::Instrument>& obj);
		QuantLib::Real qleAverageOISFixedLegBPS(const boost::shared_ptr<QuantLib::Instrument>& obj);
		QuantLib::Real qleAverageOISFixedLegNPV(const boost::shared_ptr<QuantLib::Instrument>& obj);
		QuantLib::Real qleAverageOISFairRate(const boost::shared_ptr<QuantLib::Instrument>& obj);
		QuantLib::Real qleAverageOISOvernightLegBPS(const boost::shared_ptr<QuantLib::Instrument>& obj);
		QuantLib::Real qleAverageOISOvernightLegNPV(const boost::shared_ptr<QuantLib::Instrument>& obj);
		QuantLib::Real qleAverageOISFairSpread(const boost::shared_ptr<QuantLib::Instrument>& obj);
		QuantLib::Real qleBRLCdiSwapFixedLegBPS(const boost::shared_ptr<QuantLib::Instrument>& obj);
		QuantLib::Real qleBRLCdiSwapFairRate(const boost::shared_ptr<QuantLib::Instrument>& obj);
		std::string qleBalanceGuaranteedSwapType(const boost::shared_ptr<QuantLib::Instrument>& obj);
		long qleBalanceGuaranteedSwapReferencedTranche(const boost::shared_ptr<QuantLib::Instrument>& obj);
		std::vector<QuantLib::Real> qleBalanceGuaranteedSwapFixedRate(const boost::shared_ptr<QuantLib::Instrument>& obj);
		QuantLib::DayCounter qleBalanceGuaranteedSwapFixedDayCount(const boost::shared_ptr<QuantLib::Instrument>& obj);
		std::vector<QuantLib::Real> qleBalanceGuaranteedSwapGearing(const boost::shared_ptr<QuantLib::Instrument>& obj);
		std::vector<QuantLib::Real> qleBalanceGuaranteedSwapSpread(const boost::shared_ptr<QuantLib::Instrument>& obj);
		std::vector<QuantLib::Real> qleBalanceGuaranteedSwapCappedRate(const boost::shared_ptr<QuantLib::Instrument>& obj);
		std::vector<QuantLib::Real> qleBalanceGuaranteedSwapFlooredRate(const boost::shared_ptr<QuantLib::Instrument>& obj);
		QuantLib::DayCounter qleBalanceGuaranteedSwapFloatingDayCount(const boost::shared_ptr<QuantLib::Instrument>& obj);
		QuantLib::BusinessDayConvention qleBalanceGuaranteedSwapPaymentConvention(const boost::shared_ptr<QuantLib::Instrument>& obj);
		bool qleBondRepoCashLegPays(const boost::shared_ptr<QuantLib::Instrument>& obj);
		bool qleBondTRSPayTotalReturnLeg(const boost::shared_ptr<QuantLib::Instrument>& obj);
		bool qleBondTRSPayBondCashFlowsImmediately(const boost::shared_ptr<QuantLib::Instrument>& obj);
		std::vector<QuantLib::Date> qleBondTRSValuationDates(const boost::shared_ptr<QuantLib::Instrument>& obj);
		std::vector<QuantLib::Date> qleBondTRSPaymentDates(const boost::shared_ptr<QuantLib::Instrument>& obj);
		std::vector<QuantLib::Date> qleBondTRSBondCashflowPaymentDates(const boost::shared_ptr<QuantLib::Instrument>& obj);
		QuantLib::Period qleBondTRSPayLagPeriod(const boost::shared_ptr<QuantLib::Instrument>& obj);
		bool qleCallableBondIsPerpetual(const boost::shared_ptr<QuantLib::Instrument>& obj);
		QuantLib::Date qleCashSettledAmericanOptionPaymentDate(const boost::shared_ptr<QuantLib::Instrument>& obj);
		bool qleCashSettledAmericanOptionAutomaticExercise(const boost::shared_ptr<QuantLib::Instrument>& obj);
		bool qleCashSettledAmericanOptionExercised(const boost::shared_ptr<QuantLib::Instrument>& obj);
		QuantLib::Real qleCashSettledAmericanOptionPriceAtExercise(const boost::shared_ptr<QuantLib::Instrument>& obj);
		QuantLib::Date qleCashSettledEuropeanOptionPaymentDate(const boost::shared_ptr<QuantLib::Instrument>& obj);
		bool qleCashSettledEuropeanOptionAutomaticExercise(const boost::shared_ptr<QuantLib::Instrument>& obj);
		bool qleCashSettledEuropeanOptionExercised(const boost::shared_ptr<QuantLib::Instrument>& obj);
		QuantLib::Real qleCashSettledEuropeanOptionPriceAtExercise(const boost::shared_ptr<QuantLib::Instrument>& obj);
		QuantLib::Real qleCdsOptionAtmRate(const boost::shared_ptr<QuantLib::Instrument>& obj);
		QuantLib::Real qleCdsOptionRiskyAnnuity(const boost::shared_ptr<QuantLib::Instrument>& obj);
		QuantLib::Real qleCdsOptionImpliedVolatility(const boost::shared_ptr<QuantLib::Instrument>& obj, QuantLib::Real price, const QuantLib::Handle<QuantLib::YieldTermStructure>& termStructureSwapCurrency, const QuantLib::Handle<QuantLib::YieldTermStructure>& termStructureTradeCollateral, const QuantLib::Handle<QuantLib::DefaultProbabilityTermStructure>& defaultCurve, QuantLib::Real recoveryRate, QuantLib::Real accuracy, QuantLib::Size maxEvaluations, QuantLib::Real minVol, QuantLib::Real maxVol);
		QuantLib::Currency qleCommodityForwardCurrency(const boost::shared_ptr<QuantLib::Instrument>& obj);
		std::string qleCommodityForwardPosition(const boost::shared_ptr<QuantLib::Instrument>& obj);
		QuantLib::Date qleCommodityForwardMaturityDate(const boost::shared_ptr<QuantLib::Instrument>& obj);
		bool qleCommodityForwardPhysicallySettled(const boost::shared_ptr<QuantLib::Instrument>& obj);
		QuantLib::Date qleCommodityForwardPaymentDate(const boost::shared_ptr<QuantLib::Instrument>& obj);
		QuantLib::Currency qleCommodityForwardPayCcy(const boost::shared_ptr<QuantLib::Instrument>& obj);
		QuantLib::Date qleCommodityForwardFixingDate(const boost::shared_ptr<QuantLib::Instrument>& obj);
		QuantLib::Real qleCrossCcyBasisMtMResetSwapForeignNominal(const boost::shared_ptr<QuantLib::Instrument>& obj);
		QuantLib::Currency qleCrossCcyBasisMtMResetSwapForeignCurrency(const boost::shared_ptr<QuantLib::Instrument>& obj);
		QuantLib::Real qleCrossCcyBasisMtMResetSwapForeignSpread(const boost::shared_ptr<QuantLib::Instrument>& obj);
		QuantLib::Currency qleCrossCcyBasisMtMResetSwapDomesticCurrency(const boost::shared_ptr<QuantLib::Instrument>& obj);
		QuantLib::Real qleCrossCcyBasisMtMResetSwapDomesticSpread(const boost::shared_ptr<QuantLib::Instrument>& obj);
		QuantLib::Real qleCrossCcyBasisMtMResetSwapFairForeignSpread(const boost::shared_ptr<QuantLib::Instrument>& obj);
		QuantLib::Real qleCrossCcyBasisMtMResetSwapFairDomesticSpread(const boost::shared_ptr<QuantLib::Instrument>& obj);
		QuantLib::Real qleCrossCcyBasisMtMResetSwapFairSpread(const boost::shared_ptr<QuantLib::Instrument>& obj);
		QuantLib::Real qleCrossCcyBasisSwapPayNominal(const boost::shared_ptr<QuantLib::Instrument>& obj);
		QuantLib::Currency qleCrossCcyBasisSwapPayCurrency(const boost::shared_ptr<QuantLib::Instrument>& obj);
		QuantLib::Real qleCrossCcyBasisSwapPaySpread(const boost::shared_ptr<QuantLib::Instrument>& obj);
		QuantLib::Real qleCrossCcyBasisSwapPayGearing(const boost::shared_ptr<QuantLib::Instrument>& obj);
		QuantLib::Real qleCrossCcyBasisSwapRecNominal(const boost::shared_ptr<QuantLib::Instrument>& obj);
		QuantLib::Currency qleCrossCcyBasisSwapRecCurrency(const boost::shared_ptr<QuantLib::Instrument>& obj);
		QuantLib::Real qleCrossCcyBasisSwapRecSpread(const boost::shared_ptr<QuantLib::Instrument>& obj);
		QuantLib::Real qleCrossCcyBasisSwapRecGearing(const boost::shared_ptr<QuantLib::Instrument>& obj);
		QuantLib::Real qleCrossCcyBasisSwapFairPaySpread(const boost::shared_ptr<QuantLib::Instrument>& obj);
		QuantLib::Real qleCrossCcyBasisSwapFairRecSpread(const boost::shared_ptr<QuantLib::Instrument>& obj);
		QuantLib::Real qleCrossCcyFixFloatMtMResetSwapNominal(const boost::shared_ptr<QuantLib::Instrument>& obj);
		QuantLib::Currency qleCrossCcyFixFloatMtMResetSwapFixedCurrency(const boost::shared_ptr<QuantLib::Instrument>& obj);
		QuantLib::Real qleCrossCcyFixFloatMtMResetSwapFixedRate(const boost::shared_ptr<QuantLib::Instrument>& obj);
		QuantLib::DayCounter qleCrossCcyFixFloatMtMResetSwapFixedDayCount(const boost::shared_ptr<QuantLib::Instrument>& obj);
		QuantLib::BusinessDayConvention qleCrossCcyFixFloatMtMResetSwapFixedPaymentBdc(const boost::shared_ptr<QuantLib::Instrument>& obj);
		long qleCrossCcyFixFloatMtMResetSwapFixedPaymentLag(const boost::shared_ptr<QuantLib::Instrument>& obj);
		QuantLib::Calendar qleCrossCcyFixFloatMtMResetSwapFixedPaymentCalendar(const boost::shared_ptr<QuantLib::Instrument>& obj);
		QuantLib::Currency qleCrossCcyFixFloatMtMResetSwapFloatCurrency(const boost::shared_ptr<QuantLib::Instrument>& obj);
		QuantLib::Real qleCrossCcyFixFloatMtMResetSwapFloatSpread(const boost::shared_ptr<QuantLib::Instrument>& obj);
		QuantLib::Real qleCrossCcyFixFloatMtMResetSwapFairFixedRate(const boost::shared_ptr<QuantLib::Instrument>& obj);
		QuantLib::Real qleCrossCcyFixFloatMtMResetSwapFairSpread(const boost::shared_ptr<QuantLib::Instrument>& obj);
		QuantLib::Real qleCrossCcyFixFloatSwapFixedNominal(const boost::shared_ptr<QuantLib::Instrument>& obj);
		QuantLib::Currency qleCrossCcyFixFloatSwapFixedCurrency(const boost::shared_ptr<QuantLib::Instrument>& obj);
		QuantLib::Real qleCrossCcyFixFloatSwapFixedRate(const boost::shared_ptr<QuantLib::Instrument>& obj);
		QuantLib::DayCounter qleCrossCcyFixFloatSwapFixedDayCount(const boost::shared_ptr<QuantLib::Instrument>& obj);
		QuantLib::BusinessDayConvention qleCrossCcyFixFloatSwapFixedPaymentBdc(const boost::shared_ptr<QuantLib::Instrument>& obj);
		long qleCrossCcyFixFloatSwapFixedPaymentLag(const boost::shared_ptr<QuantLib::Instrument>& obj);
		QuantLib::Calendar qleCrossCcyFixFloatSwapFixedPaymentCalendar(const boost::shared_ptr<QuantLib::Instrument>& obj);
		QuantLib::Real qleCrossCcyFixFloatSwapFloatNominal(const boost::shared_ptr<QuantLib::Instrument>& obj);
		QuantLib::Currency qleCrossCcyFixFloatSwapFloatCurrency(const boost::shared_ptr<QuantLib::Instrument>& obj);
		QuantLib::Real qleCrossCcyFixFloatSwapFloatSpread(const boost::shared_ptr<QuantLib::Instrument>& obj);
		QuantLib::BusinessDayConvention qleCrossCcyFixFloatSwapFloatPaymentBdc(const boost::shared_ptr<QuantLib::Instrument>& obj);
		long qleCrossCcyFixFloatSwapFloatPaymentLag(const boost::shared_ptr<QuantLib::Instrument>& obj);
		QuantLib::Calendar qleCrossCcyFixFloatSwapFloatPaymentCalendar(const boost::shared_ptr<QuantLib::Instrument>& obj);
		QuantLib::Real qleCrossCcyFixFloatSwapFairFixedRate(const boost::shared_ptr<QuantLib::Instrument>& obj);
		QuantLib::Real qleCrossCcyFixFloatSwapFairSpread(const boost::shared_ptr<QuantLib::Instrument>& obj);
		QuantLib::Currency qleCrossCcySwapLegCurrency(const boost::shared_ptr<QuantLib::Instrument>& obj, QuantLib::Size j);
		QuantLib::Real qleCrossCcySwapInCcyLegBPS(const boost::shared_ptr<QuantLib::Instrument>& obj, QuantLib::Size j);
		QuantLib::Real qleCrossCcySwapInCcyLegNPV(const boost::shared_ptr<QuantLib::Instrument>& obj, QuantLib::Size j);
		QuantLib::Real qleCrossCcySwapNpvDateDiscounts(const boost::shared_ptr<QuantLib::Instrument>& obj, QuantLib::Size j);
		QuantLib::Date qleCurrencySwapStartDate(const boost::shared_ptr<QuantLib::Instrument>& obj);
		QuantLib::Date qleCurrencySwapMaturityDate(const boost::shared_ptr<QuantLib::Instrument>& obj);
		QuantLib::Real qleCurrencySwapLegBPS(const boost::shared_ptr<QuantLib::Instrument>& obj, QuantLib::Size j);
		QuantLib::Real qleCurrencySwapInCcyLegBPS(const boost::shared_ptr<QuantLib::Instrument>& obj, QuantLib::Size j);
		QuantLib::Real qleCurrencySwapStartDiscounts(const boost::shared_ptr<QuantLib::Instrument>& obj, QuantLib::Size j);
		QuantLib::Real qleCurrencySwapEndDiscounts(const boost::shared_ptr<QuantLib::Instrument>& obj, QuantLib::Size j);
		QuantLib::Real qleCurrencySwapNpvDateDiscount(const boost::shared_ptr<QuantLib::Instrument>& obj);
		std::vector<std::string> qleCurrencySwapCurrencies(const boost::shared_ptr<QuantLib::Instrument>& obj);
		QuantLib::Real qleDepositFairRate(const boost::shared_ptr<QuantLib::Instrument>& obj);
		std::string qleEquityForwardName(const boost::shared_ptr<QuantLib::Instrument>& obj);
		QuantLib::Currency qleEquityForwardCurrency(const boost::shared_ptr<QuantLib::Instrument>& obj);
		std::string qleEquityForwardLongShort(const boost::shared_ptr<QuantLib::Instrument>& obj);
		QuantLib::Date qleEquityForwardMaturityDate(const boost::shared_ptr<QuantLib::Instrument>& obj);
		QuantLib::Date qleEquityForwardPayDate(const boost::shared_ptr<QuantLib::Instrument>& obj);
		QuantLib::Real qleFixedBMASwapFixedRate(const boost::shared_ptr<QuantLib::Instrument>& obj);
		QuantLib::Real qleFixedBMASwapNominal(const boost::shared_ptr<QuantLib::Instrument>& obj);
		QuantLib::Real qleFixedBMASwapFixedLegBPS(const boost::shared_ptr<QuantLib::Instrument>& obj);
		QuantLib::Real qleFixedBMASwapFixedLegNPV(const boost::shared_ptr<QuantLib::Instrument>& obj);
		QuantLib::Real qleFixedBMASwapFairRate(const boost::shared_ptr<QuantLib::Instrument>& obj);
		QuantLib::Real qleFixedBMASwapBmaLegBPS(const boost::shared_ptr<QuantLib::Instrument>& obj);
		QuantLib::Real qleFixedBMASwapBmaLegNPV(const boost::shared_ptr<QuantLib::Instrument>& obj);
		std::string qleFlexiSwapType(const boost::shared_ptr<QuantLib::Instrument>& obj);
		std::vector<QuantLib::Real> qleFlexiSwapFixedNominal(const boost::shared_ptr<QuantLib::Instrument>& obj);
		std::vector<QuantLib::Real> qleFlexiSwapFloatingNominal(const boost::shared_ptr<QuantLib::Instrument>& obj);
		std::vector<QuantLib::Real> qleFlexiSwapFixedRate(const boost::shared_ptr<QuantLib::Instrument>& obj);
		QuantLib::DayCounter qleFlexiSwapFixedDayCount(const boost::shared_ptr<QuantLib::Instrument>& obj);
		std::vector<QuantLib::Real> qleFlexiSwapGearing(const boost::shared_ptr<QuantLib::Instrument>& obj);
		std::vector<QuantLib::Real> qleFlexiSwapSpread(const boost::shared_ptr<QuantLib::Instrument>& obj);
		std::vector<QuantLib::Real> qleFlexiSwapCappedRate(const boost::shared_ptr<QuantLib::Instrument>& obj);
		std::vector<QuantLib::Real> qleFlexiSwapFlooredRate(const boost::shared_ptr<QuantLib::Instrument>& obj);
		QuantLib::DayCounter qleFlexiSwapFloatingDayCount(const boost::shared_ptr<QuantLib::Instrument>& obj);
		std::string qleFlexiSwapOptionPosition(const boost::shared_ptr<QuantLib::Instrument>& obj);
		std::vector<bool> qleFlexiSwapNotionalCanBeDecreased(const boost::shared_ptr<QuantLib::Instrument>& obj);
		QuantLib::BusinessDayConvention qleFlexiSwapPaymentConvention(const boost::shared_ptr<QuantLib::Instrument>& obj);
		QuantLib::Real qleFlexiSwapUnderlyingValue(const boost::shared_ptr<QuantLib::Instrument>& obj);
		QuantLib::Real qleFxForwardFairForwardRate(const boost::shared_ptr<QuantLib::Instrument>& obj);
		QuantLib::Currency qleFxForwardCurrency1(const boost::shared_ptr<QuantLib::Instrument>& obj);
		QuantLib::Currency qleFxForwardCurrency2(const boost::shared_ptr<QuantLib::Instrument>& obj);
		QuantLib::Date qleFxForwardMaturityDate(const boost::shared_ptr<QuantLib::Instrument>& obj);
		QuantLib::Date qleFxForwardPayDate(const boost::shared_ptr<QuantLib::Instrument>& obj);
		QuantLib::Currency qleFxForwardPayCcy(const boost::shared_ptr<QuantLib::Instrument>& obj);
		bool qleFxForwardPayCurrency1(const boost::shared_ptr<QuantLib::Instrument>& obj);
		std::string qleGenericSwaptionSettlementType(const boost::shared_ptr<QuantLib::Instrument>& obj);
		std::string qleGenericSwaptionSettlementMethod(const boost::shared_ptr<QuantLib::Instrument>& obj);
		QuantLib::Real qleGenericSwaptionUnderlyingValue(const boost::shared_ptr<QuantLib::Instrument>& obj);
		QuantLib::Real qleIndexCdsOptionAtmRate(const boost::shared_ptr<QuantLib::Instrument>& obj);
		QuantLib::Real qleIndexCdsOptionRiskyAnnuity(const boost::shared_ptr<QuantLib::Instrument>& obj);
		QuantLib::Real qleIndexCdsOptionFepAdjustedForwardPrice(const boost::shared_ptr<QuantLib::Instrument>& obj);
		QuantLib::Real qleIndexCdsOptionFepAdjustedForwardSpread(const boost::shared_ptr<QuantLib::Instrument>& obj);
		QuantLib::Real qleIndexCdsOptionImpliedVolatility(const boost::shared_ptr<QuantLib::Instrument>& obj, QuantLib::Real price, const QuantLib::Handle<QuantLib::YieldTermStructure>& termStructureSwapCurrency, const QuantLib::Handle<QuantLib::YieldTermStructure>& termStructureTradeCollateral, const QuantLib::Handle<QuantLib::DefaultProbabilityTermStructure>& dpts, QuantLib::Real recoveryRate, QuantLib::Real accuracy, QuantLib::Size maxEvaluations, QuantLib::Real minVol, QuantLib::Real maxVol);
		QuantLib::Real qleMoneyMarketFutureConvexityAdjustment(const boost::shared_ptr<QuantLib::Instrument>& obj);
		std::vector<bool> qleMultiLegOptionPayer(const boost::shared_ptr<QuantLib::Instrument>& obj);
		std::vector<std::string> qleMultiLegOptionCurrency(const boost::shared_ptr<QuantLib::Instrument>& obj);
		std::string qleMultiLegOptionSettlementType(const boost::shared_ptr<QuantLib::Instrument>& obj);
		std::string qleMultiLegOptionSettlementMethod(const boost::shared_ptr<QuantLib::Instrument>& obj);
		std::vector<QuantLib::Date> qleMultiLegOptionSettlementDates(const boost::shared_ptr<QuantLib::Instrument>& obj);
		QuantLib::Real qleMultiLegOptionUnderlyingNpv(const boost::shared_ptr<QuantLib::Instrument>& obj);
		std::string qleOutperformanceOptionOptionType(const boost::shared_ptr<QuantLib::Instrument>& obj);
		QuantLib::Real qleOutperformanceOptionKnockInPrice(const boost::shared_ptr<QuantLib::Instrument>& obj);
		QuantLib::Real qleOutperformanceOptionKnockOutPrice(const boost::shared_ptr<QuantLib::Instrument>& obj);
		std::string qlePairwiseVarianceSwapPosition(const boost::shared_ptr<QuantLib::Instrument>& obj);
		QuantLib::Real qlePairwiseVarianceSwapNotional1(const boost::shared_ptr<QuantLib::Instrument>& obj);
		QuantLib::Real qlePairwiseVarianceSwapNotional2(const boost::shared_ptr<QuantLib::Instrument>& obj);
		QuantLib::Real qlePairwiseVarianceSwapBasketNotional(const boost::shared_ptr<QuantLib::Instrument>& obj);
		QuantLib::Real qlePairwiseVarianceSwapCap(const boost::shared_ptr<QuantLib::Instrument>& obj);
		QuantLib::Real qlePairwiseVarianceSwapFloor(const boost::shared_ptr<QuantLib::Instrument>& obj);
		QuantLib::Real qlePairwiseVarianceSwapPayoffLimit(const boost::shared_ptr<QuantLib::Instrument>& obj);
		long qlePairwiseVarianceSwapAccrualLag(const boost::shared_ptr<QuantLib::Instrument>& obj);
		QuantLib::Date qlePairwiseVarianceSwapSettlementDate(const boost::shared_ptr<QuantLib::Instrument>& obj);
		QuantLib::Real qlePairwiseVarianceSwapVariance1(const boost::shared_ptr<QuantLib::Instrument>& obj);
		QuantLib::Real qlePairwiseVarianceSwapVariance2(const boost::shared_ptr<QuantLib::Instrument>& obj);
		QuantLib::Real qlePairwiseVarianceSwapBasketVariance(const boost::shared_ptr<QuantLib::Instrument>& obj);
		QuantLib::Currency qlePaymentCurrency(const boost::shared_ptr<QuantLib::Instrument>& obj);
		QuantLib::Period qleRebatedExerciseRebateSettlementPeriod(const boost::shared_ptr<QuantLib::Exercise>& obj);
		QuantLib::Calendar qleRebatedExerciseRebatePaymentCalendar(const boost::shared_ptr<QuantLib::Exercise>& obj);
		QuantLib::BusinessDayConvention qleRebatedExerciseRebatePaymentConvention(const boost::shared_ptr<QuantLib::Exercise>& obj);
		QuantLib::Currency qleRebatedExerciseRebateCurrency(const boost::shared_ptr<QuantLib::Exercise>& obj, QuantLib::Size no);
		std::vector<std::string> qleRebatedExerciseRebateCurrencies(const boost::shared_ptr<QuantLib::Exercise>& obj);
		QuantLib::Date qleRebatedExerciseExerciseDate(const boost::shared_ptr<QuantLib::Exercise>& obj, QuantLib::Size index);
		std::vector<bool> qleRiskParticipationAgreementUnderlyingPayer(const boost::shared_ptr<QuantLib::Instrument>& obj);
		std::vector<std::string> qleRiskParticipationAgreementUnderlyingCcys(const boost::shared_ptr<QuantLib::Instrument>& obj);
		bool qleRiskParticipationAgreementProtectionFeePayer(const boost::shared_ptr<QuantLib::Instrument>& obj);
		std::vector<std::string> qleRiskParticipationAgreementProtectionFeeCcys(const boost::shared_ptr<QuantLib::Instrument>& obj);
		QuantLib::Real qleRiskParticipationAgreementParticipationRate(const boost::shared_ptr<QuantLib::Instrument>& obj);
		QuantLib::Date qleRiskParticipationAgreementProtectionStart(const boost::shared_ptr<QuantLib::Instrument>& obj);
		QuantLib::Date qleRiskParticipationAgreementProtectionEnd(const boost::shared_ptr<QuantLib::Instrument>& obj);
		bool qleRiskParticipationAgreementSettlesAccrual(const boost::shared_ptr<QuantLib::Instrument>& obj);
		QuantLib::Real qleRiskParticipationAgreementFixedRecoveryRate(const boost::shared_ptr<QuantLib::Instrument>& obj);
		bool qleRiskParticipationAgreementNakedOption(const boost::shared_ptr<QuantLib::Instrument>& obj);
		QuantLib::Real qleSubPeriodsSwapNominal(const boost::shared_ptr<QuantLib::Instrument>& obj);
		bool qleSubPeriodsSwapIsPayer(const boost::shared_ptr<QuantLib::Instrument>& obj);
		QuantLib::Real qleSubPeriodsSwapFixedRate(const boost::shared_ptr<QuantLib::Instrument>& obj);
		QuantLib::Period qleSubPeriodsSwapFloatPayTenor(const boost::shared_ptr<QuantLib::Instrument>& obj);
		QuantLib::Real qleSubPeriodsSwapFairRate(const boost::shared_ptr<QuantLib::Instrument>& obj);
		QuantLib::Real qleSubPeriodsSwapFixedLegBPS(const boost::shared_ptr<QuantLib::Instrument>& obj);
		QuantLib::Real qleSubPeriodsSwapFixedLegNPV(const boost::shared_ptr<QuantLib::Instrument>& obj);
		QuantLib::Real qleSubPeriodsSwapFloatLegBPS(const boost::shared_ptr<QuantLib::Instrument>& obj);
		QuantLib::Real qleSubPeriodsSwapFloatLegNPV(const boost::shared_ptr<QuantLib::Instrument>& obj);
		QuantLib::Real qleTenorBasisSwapNominal(const boost::shared_ptr<QuantLib::Instrument>& obj);
		std::vector<QuantLib::Real> qleTenorBasisSwapNominals(const boost::shared_ptr<QuantLib::Instrument>& obj);
		QuantLib::Real qleTenorBasisSwapPaySpread(const boost::shared_ptr<QuantLib::Instrument>& obj);
		QuantLib::Real qleTenorBasisSwapRecSpread(const boost::shared_ptr<QuantLib::Instrument>& obj);
		QuantLib::Period qleTenorBasisSwapRecFrequency(const boost::shared_ptr<QuantLib::Instrument>& obj);
		QuantLib::Period qleTenorBasisSwapPayFrequency(const boost::shared_ptr<QuantLib::Instrument>& obj);
		bool qleTenorBasisSwapIncludeSpread(const boost::shared_ptr<QuantLib::Instrument>& obj);
		bool qleTenorBasisSwapSpreadOnRec(const boost::shared_ptr<QuantLib::Instrument>& obj);
		QuantLib::Real qleTenorBasisSwapPayLegBPS(const boost::shared_ptr<QuantLib::Instrument>& obj);
		QuantLib::Real qleTenorBasisSwapPayLegNPV(const boost::shared_ptr<QuantLib::Instrument>& obj);
		QuantLib::Real qleTenorBasisSwapFairPayLegSpread(const boost::shared_ptr<QuantLib::Instrument>& obj);
		QuantLib::Real qleTenorBasisSwapRecLegBPS(const boost::shared_ptr<QuantLib::Instrument>& obj);
		QuantLib::Real qleTenorBasisSwapRecLegNPV(const boost::shared_ptr<QuantLib::Instrument>& obj);
		QuantLib::Real qleTenorBasisSwapFairRecLegSpread(const boost::shared_ptr<QuantLib::Instrument>& obj);
		QuantLib::Calendar qleVarianceSwap2Calendar(const boost::shared_ptr<QuantLib::Instrument>& obj);
		bool qleVarianceSwap2AddPastDividends(const boost::shared_ptr<QuantLib::Instrument>& obj);
		QuantLib::Real qleVarianceSwap2Cap(const boost::shared_ptr<QuantLib::Instrument>& obj);
		QuantLib::Real qleVarianceSwap2Floor(const boost::shared_ptr<QuantLib::Instrument>& obj);
		bool qleVarianceSwap2NakedOption(const boost::shared_ptr<QuantLib::Instrument>& obj);

}

#endif
