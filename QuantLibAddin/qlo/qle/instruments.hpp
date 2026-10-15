/* -*- mode: c++; tab-width: 4; indent-tabs-mode: nil; c-basic-offset: 4 -*- */

#ifndef qla_qle_instruments_hpp
#define qla_qle_instruments_hpp

#include <qlo/baseinstruments.hpp>
#include <qlo/leg.hpp>
#include <ql/currency.hpp>
#include <vector>

namespace QuantLibAddin {

    class CurrencySwap : public Instrument {
      public:
        CurrencySwap(
            const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
            const std::vector<boost::shared_ptr<Leg> >& legs,
            const std::vector<bool>& payer,
            const std::vector<QuantLib::Currency>& currencies,
            bool isPhysicallySettled,
            bool isResettable,
            bool permanent);
      protected:
        OH_OBJ_CTOR(CurrencySwap, Instrument);
    };

}

#endif
