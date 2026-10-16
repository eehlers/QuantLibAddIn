/* -*- mode: c++; tab-width: 4; indent-tabs-mode: nil; c-basic-offset: 4 -*- */

#ifndef qla_qle_time_hpp
#define qla_qle_time_hpp

#include <oh/libraryobject.hpp>
#include <ql/currency.hpp>
#include <ql/time/calendar.hpp>
#include <ql/time/date.hpp>
#include <ql/termstructures/yieldtermstructure.hpp>
#include <qle/time/fxdategeneration.hpp>
#include <string>
#include <vector>

namespace QuantLibAddin {

		class FxCurrencySettlementRule :
				public ObjectHandler::LibraryObject<QuantExt::FxCurrencySettlementRule> {
			public:
				FxCurrencySettlementRule(
						const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
						const QuantLib::Currency& currency,
						QuantLib::Natural lag,
						const QuantLib::Calendar& calendar,
						bool delaysIfIntervening,
						bool permanent);
		};

		class FxSettlementConvention :
				public ObjectHandler::LibraryObject<QuantExt::FxSettlementConvention> {
			public:
				FxSettlementConvention(
						const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
						const QuantLib::Calendar& settlementCalendar,
						const std::vector<boost::shared_ptr<FxCurrencySettlementRule> >& rules,
						bool permanent);
		};

		QuantLib::Date fxSpotDate(
				const boost::shared_ptr<QuantExt::FxSettlementConvention>& convention,
				const QuantLib::Date& date);

		std::vector<QuantLib::Date> fxShortDates(
				const boost::shared_ptr<QuantExt::FxSettlementConvention>& convention,
				const QuantLib::Date& date);

		QuantLib::Natural fxSettlementConventionMaxLag(
				const boost::shared_ptr<QuantExt::FxSettlementConvention>& convention);

		QuantLib::Date dateFromTime(
				const boost::shared_ptr<QuantLib::YieldTermStructure>& ts,
				QuantLib::Time t);

		QuantLib::Date lastWeekday(
				QuantLib::Weekday dayOfWeek, QuantLib::Month month, QuantLib::Integer year);

}

#endif
