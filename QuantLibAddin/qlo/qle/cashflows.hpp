/* -*- mode: c++; tab-width: 4; indent-tabs-mode: nil; c-basic-offset: 4 -*- */

#ifndef qla_qle_cashflows_hpp
#define qla_qle_cashflows_hpp

#include <qlo/leg.hpp>
#include <ql/time/date.hpp>
#include <vector>

namespace QuantExt {
    class FxIndex;
}

namespace QuantLibAddin {

    class FXLinkedCashFlowLeg : public Leg {
      public:
        FXLinkedCashFlowLeg(
            const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
            const std::vector<QuantLib::Date>& cashFlowDates,
            const std::vector<QuantLib::Date>& fixingDates,
            const std::vector<QuantLib::Real>& foreignAmounts,
            const boost::shared_ptr<QuantExt::FxIndex>& fxIndex,
            bool permanent);
    };

    class FloatingRateFXLinkedNotionalLeg : public Leg {
      public:
        FloatingRateFXLinkedNotionalLeg(
            const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
            const QuantLib::Leg& underlying,
            const std::vector<QuantLib::Date>& fxFixingDates,
            QuantLib::Real foreignAmount,
            const boost::shared_ptr<QuantExt::FxIndex>& fxIndex,
            bool permanent);
    };

}

#endif
