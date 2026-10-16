/* -*- mode: c++; tab-width: 4; indent-tabs-mode: nil; c-basic-offset: 4 -*- */

#ifndef qla_qle_quotes_hpp
#define qla_qle_quotes_hpp

#include <qlo/quote.hpp>
#include <ql/handle.hpp>
#include <string>

namespace QuantLibAddin {

		class LogQuote : public Quote {
			public:
				LogQuote(
						const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
						const QuantLib::Handle<QuantLib::Quote>& quote,
						bool permanent);
		};

		class ExceptionQuote : public Quote {
			public:
				ExceptionQuote(
						const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
						const std::string& message,
						bool permanent);
		};

}

#endif
