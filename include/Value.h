#pragma once
#include <memory>
#include <vector>
#include <string>
#include <variant>
#include <functional>
#include <map>
#include <exception>
#include <stdexcept>

class Statement;
class Environment;

class Value {
public:
    enum Type {
        NUMBER,
        STRING,
        BOOLEAN,
        NIL,
        LIST,
        FUNCTION
    };

    Value()
        : type_(NIL)
    {}
    Value(double num)
        : type_(NUMBER)
        , number_(num)
    {}
    Value(const std::string& s)
        : type_(STRING)
        , str_(std::make_shared<std::string>(s))
    {}
    Value(bool b)
        : type_(BOOLEAN)
        , boolnum_(b)
    {}
    Value(std::shared_ptr<std::vector<Value>> ls)
        : type_(LIST)
        , list_(ls)
    {}
    Value(const std::vector<std::string>& params, std::shared_ptr<Statement> body, std::shared_ptr<Environment> clos)
        : type_(FUNCTION)
        , funcParams_(params)
        , functBody_(body)
        , funcClosure_(clos) {
    }
    Value(std::function<Value(const std::vector<Value>&)> builtin)
        : type_(FUNCTION)
        , builtinFunc_(builtin)
    {}

    Type getType() const { 
        return type_;
    }

    double asNumber() const;
    std::string asString() const;
    bool asBoolean() const;
    std::shared_ptr<std::vector<Value>> asList() const;

    const std::vector<std::string>& getFunctionParams() const {
        return funcParams_;
    }
    std::shared_ptr<Statement> getFunctionBody() const {
        return functBody_;
    }
    std::shared_ptr<Environment> getFuncClosure() const {
        return funcClosure_;
    }

    bool isBuiltinFunction() const {
        return builtinFunc_ != nullptr;
    }
    Value callBuiltin(const std::vector<Value>& args) const;

    Value operator+(const Value& other) const;
    Value operator-(const Value& other) const;
    Value operator*(const Value& other) const;
    Value operator/(const Value& other) const;
    Value operator%(const Value& other) const;
    Value pow(const Value& other) const;

    Value operator==(const Value& other) const;
    Value operator!=(const Value& other) const;
    Value operator<(const Value& other) const;
    Value operator>(const Value& other) const;
    Value operator<=(const Value& other) const;
    Value operator>=(const Value& other) const;

    Value logicalAnd(const Value& other) const;
    Value logicalOr(const Value& other) const;
    Value logicalNot() const;

    Value unaryMinus() const;
    Value unaryPlus() const;

    Value getInd(const Value& index) const;
    Value getSlice(const Value& start, const Value& end) const;

    void setInd(const Value& index, const Value& value);

    bool isTruth() const;
    std::string toString() const;

    static Value createList(const std::vector<Value>& elems = {});
    static Value createNil();

private:
    Type type_;

    double number_ = 0.0;
    std::shared_ptr<std::string> str_;
    bool boolnum_ = false;
    std::shared_ptr<std::vector<Value>> list_;

    std::vector<std::string> funcParams_;
    std::shared_ptr<Statement> functBody_;
    std::shared_ptr<Environment> funcClosure_;
    std::function<Value(const std::vector<Value>&)> builtinFunc_;

    void checkType(Type expected, const std::string& operation) const;
    void checkTypes(const std::vector<Type>& exp, const std::string& oper) const;
};

class Environment {
public:
    Environment(std::shared_ptr<Environment> par = nullptr)
        : par_(par)
    {}

    void def(const std::string& name, const Value& val);
    Value get(const std::string& name) const;
    void assign(const std::string& name, const Value& val);
    bool exists(const std::string& name) const;

    std::shared_ptr<Environment> getParent() const {
        return par_; 
    }

private:
    std::shared_ptr<Environment> par_;
    std::map<std::string, Value> vars_;
};

class RuntimeError : public std::runtime_error {
public:
    RuntimeError(const std::string& info) : std::runtime_error(info) {}
};

class ReturnException : public std::exception {
public:
    ReturnException(const Value& val) : val_(val) {}
    const Value& getValue() const {
        return val_;
    }

private:
    Value val_;
};

class BreakException : public std::exception {};
class ContinueException : public std::exception {};