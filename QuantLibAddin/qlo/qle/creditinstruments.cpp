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

#include <qlo/qle/creditinstruments.hpp>

#include <ql/time/schedule.hpp>
#include <ql/exercise.hpp>
#include <ql/instruments/creditdefaultswap.hpp>
#include <qle/instruments/cdsoption.hpp>
#include <qle/instruments/indexcreditdefaultswap.hpp>
#include <qle/instruments/indexcdsoption.hpp>
#include <qle/instruments/makecds.hpp>
#include <qle/instruments/creditlinkedswap.hpp>

using boost::shared_ptr;

namespace QuantLibAddin {

		namespace {
				typedef shared_ptr<QuantLib::Instrument> InstPtr;
				template <class T> shared_ptr<T> castTo(const InstPtr& p, const char* what) {
						shared_ptr<T> r = boost::dynamic_pointer_cast<T>(p);
						QL_REQUIRE(r, "instrument is not a " << what);
						return r;
				}
				QuantExt::CdsOption::StrikeType strikeTypeFor(const std::string& s) {
						if (s == "Spread")
								return QuantExt::CdsOption::Spread;
						if (s == "Price")
								return QuantExt::CdsOption::Price;
						QL_FAIL("unknown strike type '" << s << "', expected Spread or Price");
				}
				QuantLib::CreditDefaultSwap::ProtectionPaymentTime paymentTimeFor(const std::string& s) {
						if (s == "atDefault")
								return QuantLib::CreditDefaultSwap::ProtectionPaymentTime::atDefault;
						if (s == "atPeriodEnd")
								return QuantLib::CreditDefaultSwap::ProtectionPaymentTime::atPeriodEnd;
						if (s == "atMaturity")
								return QuantLib::CreditDefaultSwap::ProtectionPaymentTime::atMaturity;
						QL_FAIL("unknown protection payment time '" << s << "', expected atDefault, atPeriodEnd or atMaturity");
				}
				QuantExt::CreditLinkedSwap::LegType legTypeFor(const std::string& s) {
						if (s == "IndependentPayments")
								return QuantExt::CreditLinkedSwap::LegType::IndependentPayments;
						if (s == "ContingentPayments")
								return QuantExt::CreditLinkedSwap::LegType::ContingentPayments;
						if (s == "DefaultPayments")
								return QuantExt::CreditLinkedSwap::LegType::DefaultPayments;
						if (s == "RecoveryPayments")
								return QuantExt::CreditLinkedSwap::LegType::RecoveryPayments;
						QL_FAIL("unknown leg type '" << s << "'");
				}
		}

		QleCdsOption::QleCdsOption(const QleCProps& properties, const shared_ptr<QuantLib::CreditDefaultSwap>& swap,
															 const shared_ptr<QuantLib::Exercise>& exercise, bool knocksOut, QuantLib::Real strike,
															 const std::string& strikeType, QuantLib::Settlement::Type settlementType,
															 bool permanent)
		: Instrument(properties, permanent) {
				libraryObject_ = InstPtr(
						new QuantExt::CdsOption(swap, exercise, knocksOut, strike, strikeTypeFor(strikeType), settlementType));
		}

		QleIndexCreditDefaultSwap::QleIndexCreditDefaultSwap(
				const QleCProps& properties, QuantLib::Protection::Side side, QuantLib::Real notional,
				const std::vector<QuantLib::Real>& underlyingNotionals, QuantLib::Rate upfront, QuantLib::Rate spread,
				const shared_ptr<QuantLib::Schedule>& schedule, QuantLib::BusinessDayConvention paymentConvention,
				const QuantLib::DayCounter& dayCounter, bool settlesAccrual, bool paysAtDefaultTime,
				const QuantLib::Date& protectionStart, const QuantLib::Date& upfrontDate, bool permanent)
		: Instrument(properties, permanent) {
				QuantLib::CreditDefaultSwap::ProtectionPaymentTime ppt =
						paysAtDefaultTime ? QuantLib::CreditDefaultSwap::ProtectionPaymentTime::atDefault
															: QuantLib::CreditDefaultSwap::ProtectionPaymentTime::atPeriodEnd;
				libraryObject_ = InstPtr(new QuantExt::IndexCreditDefaultSwap(
						side, notional, underlyingNotionals, upfront, spread, *schedule, paymentConvention, dayCounter,
						settlesAccrual, ppt, protectionStart, upfrontDate));
		}

		QleIndexCdsOption::QleIndexCdsOption(const QleCProps& properties, const shared_ptr<QuantLib::Instrument>& swap,
																				 const shared_ptr<QuantLib::Exercise>& exercise, QuantLib::Real strike,
																				 const std::string& strikeType, QuantLib::Settlement::Type settlementType,
																				 QuantLib::Real tradeDateNotional, QuantLib::Real realisedFep,
																				 const QuantLib::Period& indexTerm, bool permanent)
		: Instrument(properties, permanent) {
				shared_ptr<QuantExt::IndexCreditDefaultSwap> cds =
						castTo<QuantExt::IndexCreditDefaultSwap>(swap, "IndexCreditDefaultSwap");
				libraryObject_ = InstPtr(new QuantExt::IndexCdsOption(cds, exercise, strike, strikeTypeFor(strikeType),
																															settlementType, tradeDateNotional, realisedFep,
																															indexTerm));
		}

		QleMakeCreditDefaultSwap::QleMakeCreditDefaultSwap(const QleCProps& properties, const QuantLib::Date& termDate,
																											 QuantLib::Real couponRate, QuantLib::Real upfrontRate,
																											 QuantLib::Protection::Side side, QuantLib::Real nominal,
																											 const QuantLib::Period& couponTenor,
																											 const QuantLib::DayCounter& dayCounter, bool settlesAccrual,
																											 bool paysAtDefaultTime, bool rebatesAccrual, bool permanent)
		: Instrument(properties, permanent) {
				shared_ptr<QuantLib::CreditDefaultSwap> cds = QuantExt::MakeCreditDefaultSwap(termDate, couponRate)
																													.withUpfrontRate(upfrontRate)
																													.withSide(side)
																													.withNominal(nominal)
																													.withCouponTenor(couponTenor)
																													.withDayCounter(dayCounter)
																													.withSettlesAccrual(settlesAccrual)
																													.withPaysAtDefaultTime(paysAtDefaultTime)
																													.withRebatesAccrual(rebatesAccrual);
				libraryObject_ = cds;
		}

		QleMakeCreditDefaultSwapTenor::QleMakeCreditDefaultSwapTenor(const QleCProps& properties, const QuantLib::Period& tenor,
				QuantLib::Real couponRate, QuantLib::Real upfrontRate, QuantLib::Protection::Side side, QuantLib::Real nominal,
				const QuantLib::Period& couponTenor, const QuantLib::DayCounter& dayCounter, bool settlesAccrual,
				bool paysAtDefaultTime, bool rebatesAccrual, bool permanent)
		: Instrument(properties, permanent) {
				shared_ptr<QuantLib::CreditDefaultSwap> cds = QuantExt::MakeCreditDefaultSwap(tenor, couponRate)
						.withUpfrontRate(upfrontRate)
						.withSide(side)
						.withNominal(nominal)
						.withCouponTenor(couponTenor)
						.withDayCounter(dayCounter)
						.withSettlesAccrual(settlesAccrual)
						.withPaysAtDefaultTime(paysAtDefaultTime)
						.withRebatesAccrual(rebatesAccrual);
				libraryObject_ = cds;
		}

		QleCreditLinkedSwap::QleCreditLinkedSwap(const QleCProps& properties, const std::vector<shared_ptr<Leg> >& legs,
																						 const std::vector<bool>& legPayers,
																						 const std::vector<std::string>& legTypes, bool settlesAccrual,
																						 QuantLib::Real fixedRecoveryRate, const std::string& defaultPaymentTime,
																						 const QuantLib::Currency& currency, bool permanent)
		: Instrument(properties, permanent) {
				QL_REQUIRE(legs.size() == legPayers.size() && legs.size() == legTypes.size(),
									 "legs, payers and leg types must have the same size");
				std::vector<QuantLib::Leg> qlLegs;
				std::vector<QuantExt::CreditLinkedSwap::LegType> types;
				for (QuantLib::Size i = 0; i < legs.size(); ++i) {
						shared_ptr<QuantLib::Leg> l;
						legs[i]->getLibraryObject(l);
						qlLegs.push_back(*l);
						types.push_back(legTypeFor(legTypes[i]));
				}
				libraryObject_ = InstPtr(new QuantExt::CreditLinkedSwap(qlLegs, legPayers, types, settlesAccrual,
																																fixedRecoveryRate,
																																paymentTimeFor(defaultPaymentTime), currency));
		}

		std::vector<QuantLib::Real> qleCdsOptionUnderlyingSpread(const shared_ptr<QuantLib::Instrument>& option) {
				return std::vector<QuantLib::Real>(
						1, castTo<QuantExt::CdsOption>(option, "QuantExt CdsOption")->underlyingSwap()->runningSpread());
		}

		std::vector<QuantLib::Real> qleIndexCdsUnderlyingNotionals(const shared_ptr<QuantLib::Instrument>& swap) {
				return castTo<QuantExt::IndexCreditDefaultSwap>(swap, "IndexCreditDefaultSwap")->underlyingNotionals();
		}

		std::vector<QuantLib::Real> qleIndexCdsOptionUnderlyingNotional(const shared_ptr<QuantLib::Instrument>& option) {
				return std::vector<QuantLib::Real>(
						1, castTo<QuantExt::IndexCdsOption>(option, "IndexCdsOption")->underlyingSwap()->notional());
		}

		std::vector<QuantLib::Date> qleCreditLinkedSwapMaturity(const shared_ptr<QuantLib::Instrument>& swap) {
				return std::vector<QuantLib::Date>(
						1, castTo<QuantExt::CreditLinkedSwap>(swap, "CreditLinkedSwap")->maturity());
		}

}
