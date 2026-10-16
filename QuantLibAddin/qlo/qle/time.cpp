/* -*- mode: c++; tab-width: 4; indent-tabs-mode: nil; c-basic-offset: 4 -*- */

#if defined(HAVE_CONFIG_H)
		#include <qlo/config.hpp>
#endif

#include <qlo/qle/time.hpp>

#include <qle/time/dateutilities.hpp>
#include <qle/utilities/time.hpp>

namespace QuantLibAddin {

		namespace {
				QuantLib::ext::optional<QuantLib::Date> optionalDate(const QuantLib::Date& d) {
						if (d == QuantLib::Date())
								return QuantLib::ext::nullopt;
						return d;
				}
		}

		FxCurrencySettlementRule::FxCurrencySettlementRule(
						const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
						const QuantLib::Currency& currency,
						QuantLib::Natural lag,
						const QuantLib::Calendar& calendar,
						bool delaysIfIntervening,
						bool permanent)
		: ObjectHandler::LibraryObject<QuantExt::FxCurrencySettlementRule>(properties, permanent)
		{
				libraryObject_ = boost::shared_ptr<QuantExt::FxCurrencySettlementRule>(
						new QuantExt::FxCurrencySettlementRule(currency, lag, calendar, delaysIfIntervening));
		}

		FxSettlementConvention::FxSettlementConvention(
						const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
						const QuantLib::Calendar& settlementCalendar,
						const std::vector<boost::shared_ptr<FxCurrencySettlementRule> >& rules,
						bool permanent)
		: ObjectHandler::LibraryObject<QuantExt::FxSettlementConvention>(properties, permanent)
		{
				std::vector<QuantExt::FxCurrencySettlementRule> qleRules;
				for (const auto& r : rules) {
						boost::shared_ptr<QuantExt::FxCurrencySettlementRule> rule;
						r->getLibraryObject(rule);
						qleRules.push_back(*rule);
				}
				libraryObject_ = boost::shared_ptr<QuantExt::FxSettlementConvention>(
						new QuantExt::FxSettlementConvention(settlementCalendar, qleRules));
		}

		QuantLib::Date fxSpotDate(
						const boost::shared_ptr<QuantExt::FxSettlementConvention>& convention,
						const QuantLib::Date& date) {
				return QuantExt::spotDate(*convention, optionalDate(date));
		}

		std::vector<QuantLib::Date> fxShortDates(
						const boost::shared_ptr<QuantExt::FxSettlementConvention>& convention,
						const QuantLib::Date& date) {
				QuantExt::ShortFxSwapDates d = QuantExt::generateShortFxDates(*convention, optionalDate(date));
				std::vector<QuantLib::Date> ret;
				ret.push_back(d.spotDate);
				ret.push_back(d.tomDate);
				ret.push_back(d.onDates ? d.onDates->startDate : QuantLib::Date());
				ret.push_back(d.onDates ? d.onDates->endDate : QuantLib::Date());
				ret.push_back(d.tnDates.startDate);
				ret.push_back(d.tnDates.endDate);
				ret.push_back(d.snDates.startDate);
				ret.push_back(d.snDates.endDate);
				return ret;
		}

		QuantLib::Natural fxSettlementConventionMaxLag(
						const boost::shared_ptr<QuantExt::FxSettlementConvention>& convention) {
				return convention->maxLag();
		}

		QuantLib::Date dateFromTime(
						const boost::shared_ptr<QuantLib::YieldTermStructure>& ts,
						QuantLib::Time t) {
				return QuantExt::dateFromTime(*ts, t);
		}

		QuantLib::Date lastWeekday(
						QuantLib::Weekday dayOfWeek, QuantLib::Month month, QuantLib::Integer year) {
				return QuantExt::DateUtilities::lastWeekday(dayOfWeek, month, year);
		}

}
