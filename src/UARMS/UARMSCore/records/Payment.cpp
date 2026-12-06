#include "Payment.h"
#include "../common/Exceptions.h"
#include "../common/Validation.h"
#include "FeeCharge.h"

#include <ctime>

namespace uarms {

std::string toString(PaymentMethod method) {
    switch (method) {
    case PaymentMethod::Cash:
        return "CASH";
    case PaymentMethod::MobileMoney:
        return "MOBILE_MONEY";
    case PaymentMethod::Bank:
        return "BANK";
    case PaymentMethod::Card:
        return "CARD";
    }
    return "CASH";
}

PaymentMethod paymentMethodFromString(const std::string& text) {
    const std::string upper = validation::toUpper(validation::trim(text));
    for (PaymentMethod method : allPaymentMethods()) {
        if (toString(method) == upper) {
            return method;
        }
    }
    throw ValidationError("Unknown payment method: " + text);
}

std::string paymentMethodLabel(PaymentMethod method) {
    switch (method) {
    case PaymentMethod::Cash:
        return "Cash";
    case PaymentMethod::MobileMoney:
        return "Mobile money";
    case PaymentMethod::Bank:
        return "Bank";
    case PaymentMethod::Card:
        return "Card";
    }
    return "Cash";
}

const std::vector<PaymentMethod>& allPaymentMethods() {
    static const std::vector<PaymentMethod> all = {PaymentMethod::Cash, PaymentMethod::MobileMoney,
                                                   PaymentMethod::Bank, PaymentMethod::Card};
    return all;
}

void Payment::validate(const Date& today) const {
    if (studentId_ <= 0) {
        throw ValidationError("A payment needs a student.");
    }
    validateAmount(amount_);
    if (!validation::isDate(paidOn_)) {
        throw ValidationError("The payment date must be a real date written YYYY-MM-DD.");
    }
    if (paidOn_ > today) { // same format, so text order is date order
        throw ValidationError("The payment date cannot be in the future.");
    }
}

Date todayDate() {
    std::time_t now = std::time(nullptr);
    std::tm parts{};
#ifdef _WIN32
    localtime_s(&parts, &now);
#else
    localtime_r(&now, &parts);
#endif
    char text[11];
    std::strftime(text, sizeof(text), "%Y-%m-%d", &parts);
    return text;
}

} // namespace uarms
