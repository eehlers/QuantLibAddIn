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

#include <qlo/qle/bondinstruments.hpp>

#include <ql/indexes/iborindex.hpp>
#include <ql/instruments/payoffs.hpp>
#include <ql/instruments/callabilityschedule.hpp>
#include <ql/instruments/dividendschedule.hpp>
#include <ql/exercise.hpp>
#include <ql/quotes/simplequote.hpp>
#include <qle/indexes/bondindex.hpp>
#include <qle/instruments/moneymarketfuture.hpp>
#include <qle/instruments/bondfuture.hpp>
#include <qle/instruments/bondfutureoption.hpp>
#include <qle/instruments/bondrepo.hpp>
#include <qle/instruments/forwardbond.hpp>
#include <qle/instruments/bondtotalreturnswap.hpp>
#include <qle/instruments/bondoption.hpp>
#include <qle/instruments/callablebond.hpp>
#include <qle/instruments/convertiblebond.hpp>

using boost::shared_ptr;

namespace QuantLibAddin {

		namespace {
				typedef shared_ptr<QuantLib::Instrument> InstPtr;
				template <class T> shared_ptr<T> castTo(const InstPtr& p, const char* what) {
						shared_ptr<T> r = boost::dynamic_pointer_cast<T>(p);
						QL_REQUIRE(r, "instrument is not a " << what);
						return r;
				}
				template <class T> shared_ptr<T> castIndex(const shared_ptr<QuantLib::Index>& p, const char* what) {
						shared_ptr<T> r = boost::dynamic_pointer_cast<T>(p);
						QL_REQUIRE(r, "index is not a " << what);
						return r;
				}
				QuantLib::Leg legOf(const shared_ptr<Leg>& leg) {
						shared_ptr<QuantLib::Leg> qlLeg;
						leg->getLibraryObject(qlLeg);
						return *qlLeg;
				}
				void checkSizes(const std::vector<QuantLib::Date>& d, const std::vector<QuantLib::Real>& p, const char* what) {
						QL_REQUIRE(d.size() == p.size(), what << " dates (" << d.size() << ") and prices (" << p.size()
																									<< ") must have the same size");
				}
				QuantLib::CallabilitySchedule callability(const std::vector<QuantLib::Date>& callDates,
																									const std::vector<QuantLib::Real>& callPrices,
																									const std::vector<QuantLib::Date>& putDates,
																									const std::vector<QuantLib::Real>& putPrices) {
						checkSizes(callDates, callPrices, "call");
						checkSizes(putDates, putPrices, "put");
						QuantLib::CallabilitySchedule s;
						for (QuantLib::Size i = 0; i < callDates.size(); ++i)
								s.push_back(shared_ptr<QuantLib::Callability>(new QuantLib::Callability(
										QuantLib::Bond::Price(callPrices[i], QuantLib::Bond::Price::Clean), QuantLib::Callability::Call,
										callDates[i])));
						for (QuantLib::Size i = 0; i < putDates.size(); ++i)
								s.push_back(shared_ptr<QuantLib::Callability>(new QuantLib::Callability(
										QuantLib::Bond::Price(putPrices[i], QuantLib::Bond::Price::Clean), QuantLib::Callability::Put,
										putDates[i])));
						return s;
				}
				std::vector<QuantExt::CallableBond::CallabilityData> callData(const std::vector<QuantLib::Date>& dates,
																																			const std::vector<QuantLib::Real>& prices,
																																			const char* what) {
						checkSizes(dates, prices, what);
						std::vector<QuantExt::CallableBond::CallabilityData> r;
						for (QuantLib::Size i = 0; i < dates.size(); ++i)
								r.push_back({dates[i], QuantExt::CallableBond::CallabilityData::ExerciseType::OnThisDate, prices[i],
														 QuantExt::CallableBond::CallabilityData::PriceType::Clean, true});
						return r;
				}
		}

		QleMoneyMarketFuture::QleMoneyMarketFuture(const QleBProps& properties,
																							 const shared_ptr<QuantLib::IborIndex>& index,
																							 const QuantLib::Date& valueDate, const QuantLib::Date& maturityDate,
																							 QuantLib::Real convexityAdjustment, bool permanent)
		: Instrument(properties, permanent) {
				QuantLib::Handle<QuantLib::Quote> ca(shared_ptr<QuantLib::Quote>(new QuantLib::SimpleQuote(convexityAdjustment)));
				if (maturityDate == QuantLib::Date())
						libraryObject_ = InstPtr(new QuantExt::MoneyMarketFuture(index, valueDate, ca));
				else
						libraryObject_ = InstPtr(new QuantExt::MoneyMarketFuture(index, valueDate, maturityDate, ca));
		}

		QleBondFuture::QleBondFuture(const QleBProps& properties, const shared_ptr<QuantLib::Index>& index,
																 QuantLib::Real contractNotional, bool isLong, const QuantLib::Date& futureSettlement,
																 bool physicalSettlement, bool permanent)
		: Instrument(properties, permanent) {
				libraryObject_ = InstPtr(new QuantExt::BondFuture(castIndex<QuantExt::BondFuturesIndex>(index, "BondFuturesIndex"),
																													contractNotional, isLong, futureSettlement,
																													physicalSettlement));
		}

		QleBondFutureOption::QleBondFutureOption(const QleBProps& properties,
																						 const shared_ptr<QuantLib::StrikedTypePayoff>& payoff,
																						 const shared_ptr<QuantLib::Exercise>& exercise, bool permanent)
		: Instrument(properties, permanent) {
				libraryObject_ = InstPtr(new QuantExt::BondFutureOption(payoff, exercise));
		}

		QleBondRepo::QleBondRepo(const QleBProps& properties, const shared_ptr<Leg>& cashLeg, bool cashLegPays,
														 const shared_ptr<QuantLib::Bond>& security, QuantLib::Real securityMultiplier,
														 bool permanent)
		: Instrument(properties, permanent) {
				libraryObject_ = InstPtr(new QuantExt::BondRepo(legOf(cashLeg), cashLegPays, security, securityMultiplier));
		}

		QleForwardBondLockRate::QleForwardBondLockRate(const QleBProps& properties, const boost::shared_ptr<QuantLib::Bond>& underlying, QuantLib::Real lockRate,
						const QuantLib::DayCounter& lockRateDayCounter, bool longInForward, const QuantLib::Date& fwdMaturityDate,
						const QuantLib::Date& fwdSettlementDate, bool isPhysicallySettled, bool knockOut, bool settlementDirty,
						QuantLib::Real compensationPayment, const QuantLib::Date& compensationPaymentDate, bool isLong,
						const QuantLib::Currency& bondCurrency, QuantLib::Real bondNotional, QuantLib::Real dv01, bool permanent)
		: Instrument(properties, permanent) {
				libraryObject_ = InstPtr(new QuantExt::ForwardBond(underlying, lockRate, lockRateDayCounter, longInForward,
						fwdMaturityDate, fwdSettlementDate, isPhysicallySettled, knockOut, settlementDirty, compensationPayment,
						compensationPaymentDate, isLong, bondCurrency, bondNotional, dv01));
		}

		QleForwardBond::QleForwardBond(const QleBProps& properties, const shared_ptr<QuantLib::Bond>& underlying,
																	 QuantLib::Real strikeAmount, const QuantLib::Date& fwdMaturityDate,
																	 const QuantLib::Date& fwdSettlementDate, bool isPhysicallySettled, bool knockOut,
																	 bool settlementDirty, QuantLib::Real compensationPayment,
																	 const QuantLib::Date& compensationPaymentDate, bool isLong,
																	 const QuantLib::Currency& bondCurrency, QuantLib::Real bondNotional, bool permanent)
		: Instrument(properties, permanent) {
				libraryObject_ = InstPtr(new QuantExt::ForwardBond(underlying, strikeAmount, fwdMaturityDate, fwdSettlementDate,
																													 isPhysicallySettled, knockOut, settlementDirty,
																													 compensationPayment, compensationPaymentDate, isLong,
																													 bondCurrency, bondNotional));
		}

		QleBondTRS::QleBondTRS(const QleBProps& properties, const shared_ptr<QuantLib::Index>& bondIndex,
													 QuantLib::Real bondNotional, QuantLib::Real initialPrice,
													 const std::vector<shared_ptr<Leg> >& fundingLegs, bool payTotalReturnLeg,
													 const std::vector<QuantLib::Date>& valuationDates,
													 const std::vector<QuantLib::Date>& paymentDates, bool permanent)
		: Instrument(properties, permanent) {
				std::vector<QuantLib::Leg> legs;
				for (QuantLib::Size i = 0; i < fundingLegs.size(); ++i)
						legs.push_back(legOf(fundingLegs[i]));
				libraryObject_ = InstPtr(new QuantExt::BondTRS(castIndex<QuantExt::BondIndex>(bondIndex, "BondIndex"),
																											 bondNotional, initialPrice, legs, payTotalReturnLeg,
																											 valuationDates, paymentDates));
		}

		QleBondOption::QleBondOption(const QleBProps& properties, const shared_ptr<QuantLib::Bond>& underlying,
																 const std::vector<QuantLib::Date>& callDates,
																 const std::vector<QuantLib::Real>& callPrices,
																 const std::vector<QuantLib::Date>& putDates,
																 const std::vector<QuantLib::Real>& putPrices, bool knocksOutOnDefault, bool permanent)
		: Instrument(properties, permanent) {
				libraryObject_ = InstPtr(new QuantExt::BondOption(underlying, callability(callDates, callPrices, putDates, putPrices),
																													knocksOutOnDefault));
		}

		QleCallableBond::QleCallableBond(const QleBProps& properties, const std::string& description,
																		 const QuantLib::Currency& currency, QuantLib::Natural settlementDays,
																		 const QuantLib::Calendar& calendar, const QuantLib::Date& issueDate,
																		 const shared_ptr<Leg>& coupons, const std::vector<QuantLib::Date>& callDates,
																		 const std::vector<QuantLib::Real>& callPrices,
																		 const std::vector<QuantLib::Date>& putDates,
																		 const std::vector<QuantLib::Real>& putPrices, bool perpetual, bool permanent)
		: Bond(properties, description, currency, permanent) {
				qlBondObject_ = shared_ptr<QuantLib::Bond>(new QuantExt::CallableBond(
						settlementDays, calendar, issueDate, legOf(coupons), callData(callDates, callPrices, "call"),
						callData(putDates, putPrices, "put"), perpetual));
				libraryObject_ = qlBondObject_;
		}

		QleConvertibleBond::QleConvertibleBond(const QleBProps& properties, const std::string& description,
																					 const QuantLib::Currency& currency, QuantLib::Natural settlementDays,
																					 const QuantLib::Calendar& calendar, const QuantLib::Date& issueDate,
																					 const shared_ptr<Leg>& coupons,
																					 const shared_ptr<QuantLib::Exercise>& exercise,
																					 QuantLib::Real conversionRatio, const std::vector<QuantLib::Date>& callDates,
																					 const std::vector<QuantLib::Real>& callPrices, bool permanent)
		: Bond(properties, description, currency, permanent) {
				qlBondObject_ = shared_ptr<QuantLib::Bond>(new QuantExt::ConvertibleBond(
						settlementDays, calendar, issueDate, legOf(coupons), exercise, conversionRatio, QuantLib::DividendSchedule(),
						callability(callDates, callPrices, std::vector<QuantLib::Date>(), std::vector<QuantLib::Real>())));
				libraryObject_ = qlBondObject_;
		}

		std::vector<QuantLib::Date> qleMoneyMarketFutureDates(const InstPtr& future) {
				shared_ptr<QuantExt::MoneyMarketFuture> f = castTo<QuantExt::MoneyMarketFuture>(future, "MoneyMarketFuture");
				std::vector<QuantLib::Date> r;
				r.push_back(f->valueDate());
				r.push_back(f->maturityDate());
				return r;
		}

		std::vector<QuantLib::Real> qleBondFutureContractNotional(const InstPtr& future) {
				return std::vector<QuantLib::Real>(1, castTo<QuantExt::BondFuture>(future, "BondFuture")->contractNotional());
		}

		std::vector<QuantLib::Real> qleBondRepoSecurityMultiplier(const InstPtr& repo) {
				return std::vector<QuantLib::Real>(1, castTo<QuantExt::BondRepo>(repo, "BondRepo")->securityMultiplier());
		}

		std::vector<QuantLib::Real> qleBondTRSPriceNotional(const InstPtr& trs) {
				shared_ptr<QuantExt::BondTRS> t = castTo<QuantExt::BondTRS>(trs, "BondTRS");
				std::vector<QuantLib::Real> r;
				r.push_back(t->initialPrice());
				r.push_back(t->bondNotional());
				return r;
		}

		std::vector<QuantLib::Date> qleCallableBondCallDates(const InstPtr& bond) {
				shared_ptr<QuantExt::CallableBond> b = castTo<QuantExt::CallableBond>(bond, "CallableBond");
				std::vector<QuantLib::Date> r;
				for (QuantLib::Size i = 0; i < b->callData().size(); ++i)
						r.push_back(b->callData()[i].exerciseDate);
				return r;
		}

		std::vector<QuantLib::Real> qleConvertibleBondConversionRatio(const InstPtr& bond) {
				return std::vector<QuantLib::Real>(
						1, castTo<QuantExt::ConvertibleBond>(bond, "ConvertibleBond")->conversionRatio());
		}

}
