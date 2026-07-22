#include <cmath>
#include <sstream>
#include <stdexcept>
#include <iomanip>

#include "Value.h"

double Value::asNumber() const {
    if (type_ == BOOLEAN) {
        return (static_cast<double>(boolnum_));
    }
    checkType(NUMBER, "number conversion");
    return number_;
}

std::string Value::asString() const {
    if (type_ == STRING) {
        return *str_;
    }
    return toString();
}

bool Value::asBoolean() const {
    if (type_ == NUMBER) {
        return (static_cast<bool>(number_));
    }
    checkType(BOOLEAN, "boolean conversion");
    return boolnum_;
}

std::shared_ptr<std::vector<Value>> Value::asList() const {
    checkType(LIST, "list conversion");
    return list_;
}

Value Value::callBuiltin(const std::vector<Value>& args) const {
    if (!isBuiltinFunction()) {
        throw RuntimeError("Not a builtin function");
    }
    return builtinFunc_(args);
}

Value Value::operator+(const Value& other) const {
    if (type_ == NUMBER && other.type_ == NUMBER) {
        return Value(number_ + other.number_);
    }
    else if (type_ == STRING && other.type_ == STRING) {
        return Value(*str_ + *other.str_);
    }
    else if (type_ == LIST && other.type_ == LIST) {
        auto result = std::make_shared<std::vector<Value>>();
        result->insert(result->end(), list_->begin(), list_->end());
        result->insert(result->end(), other.list_->begin(), other.list_->end());
        return Value(result);
    }
    else if (type_ == NUMBER && other.type_ == BOOLEAN) {
        return Value(number_ + (other.boolnum_ ? 1.0 : 0.0));
    }
    else if (type_ == BOOLEAN && other.type_ == NUMBER) {
        return Value((boolnum_ ? 1.0 : 0.0) + other.number_);
    }
    else if (type_ == BOOLEAN && other.type_ == BOOLEAN) {
        return Value((boolnum_ ? 1.0 : 0.0) + (other.boolnum_ ? 1.0 : 0.0));
    }
    throw RuntimeError("Invalid operands for +");
}

Value Value::operator-(const Value& other) const {
    if (type_ == NUMBER && other.type_ == NUMBER) {
        return Value(number_ - other.number_);
    }
    else if (type_ == STRING && other.type_ == STRING) {
        std::string res = *str_;
        std::string suff = *other.str_;
        if (res.size() >= suff.size() && res.substr(res.size() - suff.size()) == suff) {
            res = res.substr(0, res.size() - suff.size());
        }
        return Value(res);
    }
    else if (type_ == NUMBER && other.type_ == BOOLEAN) {
        return Value(number_ - (other.boolnum_ ? 1.0 : 0.0));
    }
    else if (type_ == BOOLEAN && other.type_ == NUMBER) {
        return Value((boolnum_ ? 1.0 : 0.0) - other.number_);
    }
    else if (type_ == BOOLEAN && other.type_ == BOOLEAN) {
        return Value((boolnum_ ? 1.0 : 0.0) - (other.boolnum_ ? 1.0 : 0.0));
    }
    throw RuntimeError("Invalid operands for -");
}

Value Value::operator*(const Value& other) const {
    if (type_ == NUMBER && other.type_ == NUMBER) {
        return Value(number_ * other.number_);
    }
    else if (type_ == STRING && (other.type_ == NUMBER || other.type_ == BOOLEAN)) {
        std::string res;
        double cntIter = other.number_;
        if (other.type_ == BOOLEAN) {
            cntIter = other.boolnum_;
        }
        int cntIterInt = static_cast<int>(std::abs(cntIter));
        double frac = std::abs(cntIter) - cntIterInt;

        std::string nowStr = *str_;
        if (cntIter < 0) {
            std::reverse(nowStr.begin(), nowStr.end());
        }

        for (int i = 0; i < cntIterInt; ++i) {
            res += nowStr;
        }

        if (frac > 0) {
            int ostChar = static_cast<int>(nowStr.size() * frac);
            res += nowStr.substr(0, ostChar);
        }

        return Value(res);
    }
    else if (type_ == NUMBER && other.type_ == STRING) {
        return other * (*this);
    }
    else if (type_ == LIST && (other.type_ == NUMBER || other.type_ == BOOLEAN)) {
        auto res = std::make_shared<std::vector<Value>>();
        int cnt = static_cast<int>(std::abs(other.number_));
        if (other.type_ == BOOLEAN) {
            cnt = static_cast<int>(other.boolnum_); 
        }
        if (other.number_ < 0) {
            for (int i = 0; i < cnt; ++i) {
                res->insert(res->end(), list_->rbegin(), list_->rend());
            }
        }
        else {
            for (int i = 0; i < cnt; ++i) {
                res->insert(res->end(), list_->begin(), list_->end());
            }
        }

        return Value(res);
    }
    else if (type_ == NUMBER && other.type_ == LIST) {
        return other * (*this);
    }
    else if (type_ == NUMBER && other.type_ == BOOLEAN) {
        return Value(number_ * (other.boolnum_ ? 1.0 : 0.0));
    }
    else if (type_ == BOOLEAN && other.type_ == NUMBER) {
        return Value((boolnum_ ? 1.0 : 0.0) * other.number_);
    }
    else if (type_ == BOOLEAN && other.type_ == BOOLEAN) {
        return Value((boolnum_ ? 1.0 : 0.0) * (other.boolnum_ ? 1.0 : 0.0));
    }
    throw RuntimeError("Invalid operands for *");
}

Value Value::operator/(const Value& other) const {
    double lVal = 0.0, rVal = 0.0;

    if (type_ == NUMBER) {
        lVal = number_;
    }
    else if (type_ == BOOLEAN) {
        lVal = boolnum_ ? 1.0 : 0.0;
    }
    else {
        throw RuntimeError("Invalid operands for /");
    }

    if (other.type_ == NUMBER) {
        rVal = other.number_;
    }
    else if (other.type_ == BOOLEAN) {
        rVal = other.boolnum_ ? 1.0 : 0.0;
    }
    else {
        throw RuntimeError("Invalid operands for /");
    }

    if (rVal == 0.0) {
        throw RuntimeError("Division by zero");
    }

    return Value(lVal / rVal);
}

Value Value::operator%(const Value& other) const {
    double lval = 0.0, rval = 0.0;

    if (type_ == NUMBER) {
        lval = number_;
    }
    else if (type_ == BOOLEAN) {
        lval = boolnum_ ? 1.0 : 0.0;
    }
    else {
        throw RuntimeError("Invalid operands for %");
    }

    if (other.type_ == NUMBER) {
        rval = other.number_;
    }
    else if (other.type_ == BOOLEAN) {
        rval = other.boolnum_ ? 1.0 : 0.0;
    }
    else {
        throw RuntimeError("Invalid operands for %");
    }

    if (rval == 0.0) {
        throw RuntimeError("Modulo by zero");
    }

    return Value(fmod(lval, rval));
}

Value Value::pow(const Value& other) const {
    double lVal = 0.0, rVal = 0.0;

    if (type_ == NUMBER) {
        lVal = number_;
    }
    else if (type_ == BOOLEAN) {
        lVal = boolnum_ ? 1.0 : 0.0;
    }
    else {
        throw RuntimeError("Invalid operands for ^");
    }

    if (other.type_ == NUMBER) {
        rVal = other.number_;
    }
    else if (other.type_ == BOOLEAN) {
        rVal = other.boolnum_ ? 1.0 : 0.0;
    }
    else {
        throw RuntimeError("Invalid operands for ^");
    }

    return Value(std::pow(lVal, rVal));
}

Value Value::operator==(const Value& other) const {
    if (type_ != other.type_) {
        if (type_ == NIL || other.type_ == NIL) {
            return Value(false);
        }
        if ((type_ == BOOLEAN && other.type_ == NUMBER) ||
            (type_ == NUMBER && other.type_ == BOOLEAN)) {
            double lVal = (type_ == NUMBER) ? number_ : (boolnum_ ? 1.0 : 0.0);
            double rVal = (other.type_ == NUMBER) ? other.number_ : (other.boolnum_ ? 1.0 : 0.0);
            return Value(lVal == rVal);
        }
        return Value(false);
    }

    switch (type_) {
    case NUMBER:
        return Value(number_ == other.number_);
    case STRING:
        return Value(*str_ == *other.str_);
    case BOOLEAN:
        return Value(boolnum_ == other.boolnum_);
    case NIL:
        return Value(true);
    case LIST:
        if (list_->size() != other.list_->size()) {
            return Value(false);
        }
        for (size_t i = 0; i < list_->size(); ++i) {
            if (!((*list_)[i] == (*other.list_)[i]).asBoolean()) {
                return Value(false);
            }
        }
        return Value(true);
    case FUNCTION:
        return Value(false);
    }
    return Value(false);
}

Value Value::operator!=(const Value& other) const {
    return Value(!(*this == other).asBoolean());
}

Value Value::operator<(const Value& other) const {
    if (type_ == NUMBER && other.type_ == NUMBER) {
        return Value(number_ < other.number_);
    }
    else if (type_ == STRING && other.type_ == STRING) {
        return Value(*str_ < *other.str_);
    }
    else if ((type_ == BOOLEAN && other.type_ == NUMBER) ||
        (type_ == NUMBER && other.type_ == BOOLEAN) ||
        (type_ == BOOLEAN && other.type_ == BOOLEAN)) {
        double lval = (type_ == NUMBER) ? number_ : (boolnum_ ? 1.0 : 0.0);
        double rval = (other.type_ == NUMBER) ? other.number_ : (other.boolnum_ ? 1.0 : 0.0);
        return Value(lval < rval);
    }
    throw RuntimeError("Invalid operands for <");
}

Value Value::operator>(const Value& other) const {
    if (type_ == NUMBER && other.type_ == NUMBER) {
        return Value(number_ > other.number_);
    }
    else if (type_ == STRING && other.type_ == STRING) {
        return Value(*str_ > *other.str_);
    }
    else if ((type_ == BOOLEAN && other.type_ == NUMBER) ||
        (type_ == NUMBER && other.type_ == BOOLEAN) ||
        (type_ == BOOLEAN && other.type_ == BOOLEAN)) {
        double lval = (type_ == NUMBER) ? number_ : (boolnum_ ? 1.0 : 0.0);
        double rval = (other.type_ == NUMBER) ? other.number_ : (other.boolnum_ ? 1.0 : 0.0);
        return Value(lval > rval);
    }
    throw RuntimeError("Invalid operands for >");
}

Value Value::operator<=(const Value& other) const {
    return Value(!(*this > other).asBoolean());
}

Value Value::operator>=(const Value& other) const {
    return Value(!(*this < other).asBoolean());
}

Value Value::logicalAnd(const Value& other) const {
    return Value(isTruth() && other.isTruth());
}

Value Value::logicalOr(const Value& other) const {
    return Value(isTruth() || other.isTruth());
}

Value Value::logicalNot() const {
    return Value(!isTruth());
}

Value Value::unaryMinus() const {
    if (type_ == NUMBER) {
        return Value(-number_);
    }
    else if (type_ == BOOLEAN) {
        return Value(-(boolnum_ ? 1.0 : 0.0));
    }
    throw RuntimeError("Invalid operand for unary -");
}

Value Value::unaryPlus() const {
    if (type_ == NUMBER) {
        return Value(number_);
    }
    else if (type_ == BOOLEAN) {
        return Value(boolnum_ ? 1.0 : 0.0);
    }
    throw RuntimeError("Invalid operand for unary +");
}

Value Value::getInd(const Value& ind) const {
    ind.checkTypes({ NUMBER }, "indexing");

    int idx = static_cast<int>(ind.number_);

    if (type_ == STRING) {
        int sz = static_cast<int>(str_->size());
        if (idx < 0) idx += sz;

        if (idx < 0 || idx >= sz) {
            throw RuntimeError("String index out of range");
        }

        return Value(std::string(1, (*str_)[idx]));
    }
    else if (type_ == LIST) {
        int sz = static_cast<int>(list_->size());
        if (idx < 0) idx += sz;

        if (idx < 0 || idx >= sz) {
            throw RuntimeError("List index out of range");
        }

        return (*list_)[idx];
    }

    throw RuntimeError("Object does not have indexes");
}

Value Value::getSlice(const Value& start, const Value& end) const {
    int sIdx = 0, eIdx = 0;

    if (start.type_ != NIL) {
        start.checkTypes({ NUMBER }, "slice start");
        sIdx = static_cast<int>(start.number_);
    }

    if (type_ == STRING) {
        int sz = static_cast<int>(str_->size());

        if (end.type_ == NIL) {
            eIdx = sz;
        }
        else {
            end.checkTypes({ NUMBER }, "slice end");
            eIdx = static_cast<int>(end.number_);
        }

        if (sIdx < 0) sIdx += sz;
        if (eIdx < 0) eIdx += sz;

        sIdx = std::max(0, std::min(sIdx, sz));
        eIdx = std::max(0, std::min(eIdx, sz));

        if (sIdx >= eIdx) {
            return Value(std::string());
        }

        return Value(str_->substr(sIdx, eIdx - sIdx));
    }
    else if (type_ == LIST) {
        int sz = static_cast<int>(list_->size());

        if (end.type_ == NIL) {
            eIdx = sz;
        }
        else {
            end.checkTypes({ NUMBER }, "slice end");
            eIdx = static_cast<int>(end.number_);
        }

        if (sIdx < 0) sIdx += sz;
        if (eIdx < 0) eIdx += sz;

        sIdx = std::max(0, std::min(sIdx, sz));
        eIdx = std::max(0, std::min(eIdx, sz));

        auto res = std::make_shared<std::vector<Value>>();
        if (sIdx < eIdx) {
            res->insert(res->end(), list_->begin() + sIdx, list_->begin() + eIdx);
        }

        return Value(res);
    }

    throw RuntimeError("Object is not sliceable");
}
bool Value::isTruth() const {
    switch (type_) {
    case BOOLEAN:
        return boolnum_;
    case NUMBER:
        return number_ != 0.0;
    case STRING:
        return !str_->empty();
    case LIST:
        return !list_->empty();
    case NIL:
        return false;
    case FUNCTION:
        return true;
    }
    return false;
}

std::string Value::toString() const {
    switch (type_) {
    case NUMBER:
    {
        if (number_ == std::floor(number_)) {
            long long int_val = static_cast<long long>(number_);
            return std::to_string(int_val);
        }
        else {
            std::ostringstream oss;
            oss << number_;
            return oss.str();
        }
    }
    case STRING:
        return *str_;
    case BOOLEAN:
        return boolnum_ ? "true" : "false";
    case NIL:
        return "nil";
    case LIST:
    {
        std::string res = "[";
        for (size_t i = 0; i < list_->size(); ++i) {
            if (i > 0) res += ", ";
            res += (*list_)[i].toString();
        }
        res += "]";
        return res;
    }
    case FUNCTION:
        return "<function>";
    }
    return "";
}

Value Value::createList(const std::vector<Value>& elems) {
    return Value(std::make_shared<std::vector<Value>>(elems));
}

Value Value::createNil() {
    return Value();
}

void Value::checkType(Type exp, const std::string& oper) const {
    if (type_ != exp) {
        throw RuntimeError("Type error in " + oper);
    }
}

void Value::checkTypes(const std::vector<Type>& exp, const std::string& oper) const {
    for (Type t : exp) {
        if (type_ == t) return;
    }
    throw RuntimeError("Type error in " + oper);
}

void Environment::def(const std::string& name, const Value& value) {
    vars_[name] = value;
}

Value Environment::get(const std::string& name) const {
    auto it = vars_.find(name);
    if (it != vars_.end()) {
        return it->second;
    }

    if (par_) {
        return par_->get(name);
    }

    throw RuntimeError("Undefined variable: " + name);
}

void Environment::assign(const std::string& name, const Value& value) {
    auto it = vars_.find(name);
    if (it != vars_.end()) {
        it->second = value;
        return;
    }

    if (par_) {
        try {
            par_->assign(name, value);
            return;
        }
        catch (const RuntimeError&) {}
    }

    vars_[name] = value;
}

bool Environment::exists(const std::string& name) const {
    if (vars_.find(name) != vars_.end()) {
        return true;
    }

    if (par_) {
        return par_->exists(name);
    }

    return false;
}

void Value::setInd(const Value& index, const Value& val) {
    if (type_ != LIST && type_ != STRING) {
        throw RuntimeError("Cannot index non-list/string value");
    }

    if (index.getType() != NUMBER) {
        throw RuntimeError("Index must be a number");
    }

    int idx = static_cast<int>(index.asNumber());

    if (type_ == LIST) {
        auto list = asList();
        if (idx < 0)
            idx += static_cast<int>(list->size());
        
        if (idx < 0 || idx >= static_cast<int>(list->size())) {
            throw RuntimeError("List index out of range");
        }
        (*list)[idx] = val;
    }
    else if (type_ == STRING) {
        if (val.getType() != STRING || val.asString().size() != 1) {
            throw RuntimeError("Can only assign single character to string index");
        }
        std::string& str = *str_;
        if (idx < 0) 
            idx += static_cast<int>(str.size());

        if (idx < 0 || idx >= static_cast<int>(str.size())) {
            throw RuntimeError("String index out of range");
        }
        str[idx] = val.asString()[0];
    }
}