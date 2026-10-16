/* -*- mode: c++; tab-width: 4; indent-tabs-mode: nil; c-basic-offset: 4 -*- */

#if defined(HAVE_CONFIG_H)
		#include <qlo/config.hpp>
#endif

#include <qlo/qle/quotes.hpp>

#include <qle/quotes/exceptionquote.hpp>
#include <qle/quotes/logquote.hpp>

namespace QuantLibAddin {

		LogQuote::LogQuote(
						const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
						const QuantLib::Handle<QuantLib::Quote>& quote,
						bool permanent)
		: Quote(properties, permanent)
		{
				libraryObject_ = boost::shared_ptr<QuantLib::Quote>(new QuantExt::LogQuote(quote));
		}

		ExceptionQuote::ExceptionQuote(
						const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
						const std::string& message,
						bool permanent)
		: Quote(properties, permanent)
		{
				libraryObject_ = boost::shared_ptr<QuantLib::Quote>(new QuantExt::ExceptionQuote(message));
		}

}
