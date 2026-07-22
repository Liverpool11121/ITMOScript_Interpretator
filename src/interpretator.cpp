#include <cmath>
#include <random>
#include <algorithm>
#include <sstream>
#include <cctype>
#include <stdexcept>

#include "interpretator.h"

Interpreter::Interpreter(std::istream& in, std::ostream& out)
    : in_(in)
    , out_(out)
{
    globs_ = std::make_shared<Environment>();
    currEnv_ = globs_;
    setupBuiltins();
}

void Interpreter::interpret(std::unique_ptr<Program> prog) {
    try {
        prog->accept(*this);
    }
    catch (const RuntimeError& e) {
        out_ << "Runtime Error: " << e.what() << std::endl;
        throw;
    }
}

void Interpreter::setupBuiltins() {
    globs_->def("abs", Value([this](const std::vector<Value>& args) { return builtinAbs(args); }));
    globs_->def("ceil", Value([this](const std::vector<Value>& args) { return builtinCeil(args); }));
    globs_->def("floor", Value([this](const std::vector<Value>& args) { return builtinFloor(args); }));
    globs_->def("round", Value([this](const std::vector<Value>& args) { return builtinRound(args); }));
    globs_->def("sqrt", Value([this](const std::vector<Value>& args) { return builtinSqrt(args); }));
    globs_->def("rnd", Value([this](const std::vector<Value>& args) { return builtinRnd(args); }));
    globs_->def("parse_num", Value([this](const std::vector<Value>& args) { return builtinParseNum(args); }));
    globs_->def("to_string", Value([this](const std::vector<Value>& args) { return builtinToString(args); }));

    globs_->def("len", Value([this](const std::vector<Value>& args) { return builtinLen(args); }));
    globs_->def("lower", Value([this](const std::vector<Value>& args) { return builtinLower(args); }));
    globs_->def("upper", Value([this](const std::vector<Value>& args) { return builtinUpper(args); }));
    globs_->def("split", Value([this](const std::vector<Value>& args) { return builtinSplit(args); }));
    globs_->def("join", Value([this](const std::vector<Value>& args) { return builtinJoin(args); }));
    globs_->def("replace", Value([this](const std::vector<Value>& args) { return builtinReplace(args); }));

    globs_->def("range", Value([this](const std::vector<Value>& args) { return builtinRange(args); }));
    globs_->def("push", Value([this](const std::vector<Value>& args) { return builtinPush(args); }));
    globs_->def("pop", Value([this](const std::vector<Value>& args) { return builtinPop(args); }));
    globs_->def("insert", Value([this](const std::vector<Value>& args) { return builtinInsert(args); }));
    globs_->def("remove", Value([this](const std::vector<Value>& args) { return builtinRemove(args); }));
    globs_->def("sort", Value([this](const std::vector<Value>& args) { return builtinSort(args); }));

    globs_->def("print", Value([this](const std::vector<Value>& args) { return builtinPrint(args); }));
    globs_->def("println", Value([this](const std::vector<Value>& args) { return builtinPrintln(args); }));
    globs_->def("read", Value([this](const std::vector<Value>& args) { return builtinRead(args); }));
    globs_->def("stacktrace", Value([this](const std::vector<Value>& args) { return builtinStacktrace(args); }));
}

void Interpreter::visit(LiteralExpression& node) {
    std::visit([this](const auto& val) {
        using T = std::decay_t<decltype(val)>;
        if constexpr (std::is_same_v<T, double>) {
            lastVal_ = Value(val);
        }
        else if constexpr (std::is_same_v<T, std::string>) {
            lastVal_ = Value(val);
        }
        else if constexpr (std::is_same_v<T, bool>) {
            lastVal_ = Value(val);
        }
        else if constexpr (std::is_same_v<T, std::nullptr_t>) {
            lastVal_ = Value::createNil();
        }
        }, node.val);
}

void Interpreter::visit(IdentifierExpression& node) {
    try {
        lastVal_ = currEnv_->get(node.name);
    }
    catch (const RuntimeError&) {
        throw RuntimeError("Undefined variable '" + node.name + "'");
    }
}

void Interpreter::visit(BinaryExpression& node) {
    node.left->accept(*this);
    Value left = lastVal_;

    node.right->accept(*this);
    Value right = lastVal_;

    if (node.oper == "+") {
        lastVal_ = left + right;
    }
    else if (node.oper == "-") {
        lastVal_ = left - right;
    }
    else if (node.oper == "*") {
        lastVal_ = left * right;
    }
    else if (node.oper == "/") {
        lastVal_ = left / right;
    }
    else if (node.oper == "%") {
        lastVal_ = left % right;
    }
    else if (node.oper == "^") {
        lastVal_ = left.pow(right);
    }
    else if (node.oper == "==") {
        lastVal_ = left == right;
    }
    else if (node.oper == "!=") {
        lastVal_ = left != right;
    }
    else if (node.oper == "<") {
        lastVal_ = left < right;
    }
    else if (node.oper == ">") {
        lastVal_ = left > right;
    }
    else if (node.oper == "<=") {
        lastVal_ = left <= right;
    }
    else if (node.oper == ">=") {
        lastVal_ = left >= right;
    }
    else if (node.oper == "and") {
        lastVal_ = left.logicalAnd(right);
    }
    else if (node.oper == "or") {
        lastVal_ = left.logicalOr(right);
    }
    else {
        throw RuntimeError("Unknown binary operator: " + node.oper);
    }
}

void Interpreter::visit(UnaryExpression& node) {
    node.expres->accept(*this);
    Value oper = lastVal_;

    if (node.oper == "-") {
        lastVal_ = oper.unaryMinus();
    }
    else if (node.oper == "+") {
        lastVal_ = oper.unaryPlus();
    }
    else if (node.oper == "not") {
        lastVal_ = oper.logicalNot();
    }
    else {
        throw RuntimeError("Unknown unary operator: " + node.oper);
    }
}

void Interpreter::visit(FunctionCallExpression& node) {
    node.func->accept(*this);
    Value funct = lastVal_;

    std::vector<Value> args;
    for (const auto& arg : node.args) {
        arg->accept(*this);
        args.push_back(lastVal_);
    }

    lastVal_ = callFunc(funct, args);
}

void Interpreter::visit(IndexExpression& node) {
    node.exprPtr->accept(*this);
    Value object = lastVal_;

    if (node.endInd) {
        Value start = Value::createNil();
        Value end = Value::createNil();

        if (node.ind) {
            node.ind->accept(*this);
            start = lastVal_;
        }

        node.endInd->accept(*this);
        end = lastVal_;

        lastVal_ = object.getSlice(start, end);
    }
    else {
        if (node.ind) {
            node.ind->accept(*this);
            Value ind = lastVal_;
            lastVal_ = object.getInd(ind);
        }
        else {
            lastVal_ = object.getSlice(Value::createNil(), Value::createNil());
        }
    }
}

void Interpreter::visit(ListExpression& node) {
    std::vector<Value> elems;
    for (const auto& expr : node.listExp) {
        expr->accept(*this);
        elems.push_back(lastVal_);
    }
    lastVal_ = Value::createList(elems);
}

void Interpreter::visit(FunctionExpression& node) {
    lastVal_ = Value(node.params, std::shared_ptr<Statement>(node.statPtr.release()), currEnv_);
}

void Interpreter::visit(AssignmentStatement& node) {
    node.val->accept(*this);
    Value val = lastVal_;

    if (node.oper == "=") {
        currEnv_->def(node.id, val);
    }
    else {
        Value current = currEnv_->get(node.id);
        Value result;

        if (node.oper == "+=") {
            result = current + val;
        }
        else if (node.oper == "-=") {
            result = current - val;
        }
        else if (node.oper == "*=") {
            result = current * val;
        }
        else if (node.oper == "/=") {
            result = current / val;
        }
        else if (node.oper == "%=") {
            result = current % val;
        }
        else if (node.oper == "^=") {
            result = current.pow(val);
        }
        else {
            throw RuntimeError("Unknown assignment operator: " + node.oper);
        }

        currEnv_->assign(node.id, result);
    }
}

void Interpreter::visit(BlockStatement& node) {
    exeBlock(node.stats, std::make_shared<Environment>(currEnv_));
}

void Interpreter::visit(ExpressionStatement& node) {
    node.expr->accept(*this);
}

void Interpreter::visit(IfStatement& node) {
    node.cond->accept(*this);
    if (lastVal_.isTruth()) {
        node.thenBr->accept(*this);
    }
    else if (node.elseBr) {
        node.elseBr->accept(*this);
    }
}

void Interpreter::visit(WhileStatement& node) {
    try {
        while (true) {
            node.cond->accept(*this);
            if (!lastVal_.isTruth())
                break;

            try {
                node.stat->accept(*this);
            }
            catch (const ContinueException&) {
                continue;
            }
        }
    }
    catch (const BreakException&) {
    }
}

void Interpreter::visit(ForStatement& node) {
    node.iter->accept(*this);
    Value iterat = lastVal_;

    if (iterat.getType() != Value::LIST && iterat.getType() != Value::STRING) {
        throw RuntimeError("Can only iterate over lists and strings");
    }

    std::shared_ptr<Environment> loopEnv = std::make_shared<Environment>(currEnv_);
    std::shared_ptr<Environment> prev = currEnv_;
    currEnv_ = loopEnv;

    try {
        if (iterat.getType() == Value::LIST) {
            auto list = iterat.asList();
            for (const auto& item : *list) {
                currEnv_->def(node.variate, item);
                try {
                    node.stat->accept(*this);
                }
                catch (const ContinueException&) {
                    continue;
                }
            }
        }
        else if (iterat.getType() == Value::STRING) {
            std::string str = iterat.asString();
            for (char c : str) {
                currEnv_->def(node.variate, Value(std::string(1, c)));
                try {
                    node.stat->accept(*this);
                }
                catch (const ContinueException&) {
                    continue;
                }
            }
        }
    }
    catch (const BreakException&) {}

    currEnv_ = prev;
}

void Interpreter::visit(ReturnStatement& node) {
    if (node.val) {
        node.val->accept(*this);
        throw ReturnException(lastVal_);
    }
    else {
        throw ReturnException(Value::createNil());
    }
}

void Interpreter::visit(BreakStatement& node) {
    throw BreakException();
}

void Interpreter::visit(ContinueStatement& node) {
    throw ContinueException();
}

void Interpreter::visit(UsingStatement& node) {}

void Interpreter::visit(IndexAssignmentStatement& node) {
    node.object->accept(*this);
    Value object = lastVal_;

    node.index->accept(*this);
    Value ind = lastVal_;

    node.value->accept(*this);
    Value val = lastVal_;

    if (node.oper == "=") {
        object.setInd(ind, val);
    }
    else {
        Value curr = object.getInd(ind);
        Value res;

        if (node.oper == "+=") {
            res = curr + val;
        }
        else if (node.oper == "-=") {
            res = curr - val;
        }
        else if (node.oper == "*=") {
            res = curr * val;
        }
        else if (node.oper == "/=") {
            res = curr / val;
        }
        else if (node.oper == "%=") {
            res = curr % val;
        }
        else if (node.oper == "^=") {
            res = curr.pow(val);
        }
        else {
            throw RuntimeError("Unknown assignment operator: " + node.oper);
        }

        object.setInd(ind, res);
    }
}
void Interpreter::visit(Program& node) {
    for (const auto& stat : node.stats) {
        stat->accept(*this);
    }
}

void Interpreter::exeBlock(const std::vector<std::unique_ptr<Statement>>& statements, std::shared_ptr<Environment> envir) {
    std::shared_ptr<Environment> prev = currEnv_;
    currEnv_ = envir;

    try {
        for (const auto& statement : statements) {
            statement->accept(*this);
        }
    }
    catch (...) {
        currEnv_ = prev;
        throw;
    }

    currEnv_ = prev;
}

Value Interpreter::callFunc(const Value& func, const std::vector<Value>& args) {
    if (func.getType() != Value::FUNCTION) {
        throw RuntimeError("Cannot call non-function value");
    }

    if (func.isBuiltinFunction()) {
        return func.callBuiltin(args);
    }

    const auto& params = func.getFunctionParams();
    if (args.size() != params.size()) {
        throw RuntimeError("Expected " + std::to_string(params.size()) +
                           " arguments, got " + std::to_string(args.size()));
    }

    std::shared_ptr<Environment> funcEnv = std::make_shared<Environment>(func.getFuncClosure());

    for (size_t i = 0; i < params.size(); i++) {
        funcEnv->def(params[i], args[i]);
    }

    std::shared_ptr<Environment> prev = currEnv_;
    currEnv_ = funcEnv;

    try {
        func.getFunctionBody()->accept(*this);
        currEnv_ = prev;
        return Value::createNil();
    }
    catch (const ReturnException& ret) {
        currEnv_ = prev;
        return ret.getValue();
    }
    catch (...) {
        currEnv_ = prev;
        throw;
    }
}

Value Interpreter::builtinPrint(const std::vector<Value>& args) {
    for (size_t i = 0; i < args.size(); i++) {
        if (i > 0) 
            out_ << " ";

        out_ << args[i].toString();
    }
    return Value::createNil();
}

Value Interpreter::builtinPrintln(const std::vector<Value>& args) {
    builtinPrint(args);
    out_ << std::endl;
    return Value::createNil();
}

Value Interpreter::builtinRead(const std::vector<Value>& args) {
    std::string line;
    std::getline(in_, line);
    return Value(line);
}

Value Interpreter::builtinLen(const std::vector<Value>& args) {
    if (args.size() != 1) {
        throw RuntimeError("len() takes 1 argument");
    }

    const Value& arg = args[0];
    if (arg.getType() == Value::STRING) {
        return Value(static_cast<double>(arg.asString().length()));
    }
    else if (arg.getType() == Value::LIST) {
        return Value(static_cast<double>(arg.asList()->size()));
    }
    else {
        throw RuntimeError("len() argument must be string or list");
    }
}

Value Interpreter::builtinAbs(const std::vector<Value>& args) {
    if (args.size() != 1) {
        throw RuntimeError("abs() takes 1 argument");
    }
    if (args[0].getType() != Value::NUMBER) {
        throw RuntimeError("abs() argument must be a number");
    }
    return Value(std::abs(args[0].asNumber()));
}

Value Interpreter::builtinCeil(const std::vector<Value>& args) {
    if (args.size() != 1) {
        throw RuntimeError("ceil() takes 1 argument");
    }
    if (args[0].getType() != Value::NUMBER) {
        throw RuntimeError("ceil() argument must be a number");
    }
    return Value(std::ceil(args[0].asNumber()));
}

Value Interpreter::builtinFloor(const std::vector<Value>& args) {
    if (args.size() != 1) {
        throw RuntimeError("floor() takes 1 argument");
    }
    if (args[0].getType() != Value::NUMBER) {
        throw RuntimeError("floor() argument must be a number");
    }
    return Value(std::floor(args[0].asNumber()));
}

Value Interpreter::builtinRound(const std::vector<Value>& args) {
    if (args.size() != 1) {
        throw RuntimeError("round() takes 1 argument");
    }
    if (args[0].getType() != Value::NUMBER) {
        throw RuntimeError("round() argument must be a number");
    }
    return Value(std::round(args[0].asNumber()));
}

Value Interpreter::builtinSqrt(const std::vector<Value>& args) {
    if (args.size() != 1) {
        throw RuntimeError("sqrt() takes 1 argument");
    }
    if (args[0].getType() != Value::NUMBER && args[0].getType() != Value::BOOLEAN) {
        throw RuntimeError("sqrt() argument must be a number");
    }
    double val = args[0].asNumber();
    if (val < 0) {
        throw RuntimeError("sqrt() of negative number");
    }
    return Value(std::sqrt(val));
}

Value Interpreter::builtinRnd(const std::vector<Value>& args) {
    if (args.size() != 1) {
        throw RuntimeError("rnd() takes 1 argument");
    }
    if (args[0].getType() != Value::NUMBER) {
        throw RuntimeError("rnd() argument must be a number");
    }

    int n = static_cast<int>(args[0].asNumber());
    n = std::abs(n);

    static std::random_device rd;
    static std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis(0, n - 1);

    return Value(static_cast<double>(dis(gen)));
}

Value Interpreter::builtinParseNum(const std::vector<Value>& args) {
    if (args.size() != 1) {
        throw RuntimeError("parse_num() takes 1 argument");
    }
    if (args[0].getType() != Value::STRING) {
        throw RuntimeError("parse_num() argument must be a string");
    }

    std::string str = args[0].asString();
    try {
        double result = std::stod(str);
        return Value(result);
    }
    catch (...) {
        return Value::createNil();
    }
}

Value Interpreter::builtinToString(const std::vector<Value>& args) {
    if (args.size() != 1) {
        throw RuntimeError("to_string() takes 1 argument");
    }
    if (args[0].getType() != Value::NUMBER && args[0].getType() != Value::BOOLEAN) {
        throw RuntimeError("to_string() argument must be a number");
    }
    return Value(std::to_string(args[0].asNumber()));
}

Value Interpreter::builtinLower(const std::vector<Value>& args) {
    if (args.size() != 1) {
        throw RuntimeError("lower() takes 1 argument");
    }
    if (args[0].getType() != Value::STRING) {
        throw RuntimeError("lower() argument must be a string");
    }

    std::string str = args[0].asString();
    std::transform(str.begin(), str.end(), str.begin(), ::tolower);
    return Value(str);
}

Value Interpreter::builtinUpper(const std::vector<Value>& args) {
    if (args.size() != 1) {
        throw RuntimeError("upper() takes 1 argument");
    }
    if (args[0].getType() != Value::STRING) {
        throw RuntimeError("upper() argument must be a string");
    }

    std::string str = args[0].asString();
    std::transform(str.begin(), str.end(), str.begin(), ::toupper);
    return Value(str);
}

Value Interpreter::builtinSplit(const std::vector<Value>& args) {
    if (args.size() != 2) {
        throw RuntimeError("split() takes 2 arguments");
    }
    if (args[0].getType() != Value::STRING || args[1].getType() != Value::STRING) {
        throw RuntimeError("split() arguments must be strings");
    }

    std::string str = args[0].asString();
    std::string delim = args[1].asString();

    std::vector<Value> res;
    if (delim.empty()) {
        for (char c : str) {
            res.push_back(Value(std::string(1, c)));
        }
    }
    else {
        size_t start = 0;
        size_t end = str.find(delim);

        while (end != std::string::npos) {
            res.push_back(Value(str.substr(start, end - start)));
            start = end + delim.length();
            end = str.find(delim, start);
        }
        res.push_back(Value(str.substr(start)));
    }

    return Value::createList(res);
}

Value Interpreter::builtinJoin(const std::vector<Value>& args) {
    if (args.size() != 2) {
        throw RuntimeError("join() takes 2 arguments");
    }
    if (args[0].getType() != Value::LIST || args[1].getType() != Value::STRING) {
        throw RuntimeError("join() expects list and string arguments");
    }

    auto list = args[0].asList();
    std::string delim = args[1].asString();

    std::string result;
    for (size_t i = 0; i < list->size(); i++) {
        if (i > 0) result += delim;
        result += (*list)[i].toString();
    }

    return Value(result);
}

Value Interpreter::builtinReplace(const std::vector<Value>& args) {
    if (args.size() != 3) {
        throw RuntimeError("replace() takes 3 arguments");
    }
    if (args[0].getType() != Value::STRING ||
        args[1].getType() != Value::STRING ||
        args[2].getType() != Value::STRING) {
        throw RuntimeError("replace() arguments must be strings");
    }

    std::string str = args[0].asString();
    std::string oldStr = args[1].asString();
    std::string newStr = args[2].asString();

    size_t pos = 0;
    while ((pos = str.find(oldStr, pos)) != std::string::npos) {
        str.replace(pos, oldStr.length(), newStr);
        pos += newStr.length();
    }

    return Value(str);
}

Value Interpreter::builtinRange(const std::vector<Value>& args) {
    if (args.size() < 1 || args.size() > 3) {
        throw RuntimeError("range() takes 1, 2 or 3 arguments");
    }

    for (const auto& arg : args) {
        if (arg.getType() != Value::NUMBER) {
            throw RuntimeError("range() arguments must be numbers");
        }
    }

    double start = 0.0;
    double end = 0.0;
    double step = 1.0;

    if (args.size() == 1) {
        end = args[0].asNumber();
    }
    else if (args.size() == 2) {
        start = args[0].asNumber();
        end = args[1].asNumber();
    }
    else {
        start = args[0].asNumber();
        end = args[1].asNumber();
        step = args[2].asNumber();
    }

    if (step == 0) {
        throw RuntimeError("range() step cannot be zero");
    }

    std::vector<Value> result;
    if (step > 0) {
        for (double i = start; i < end; i += step) {
            result.push_back(Value(i));
        }
    }
    else {
        for (double i = start; i > end; i += step) {
            result.push_back(Value(i));
        }
    }

    return Value::createList(result);
}

Value Interpreter::builtinPush(const std::vector<Value>& args) {
    if (args.size() != 2) {
        throw RuntimeError("push() takes 2 arguments");
    }
    if (args[0].getType() != Value::LIST) {
        throw RuntimeError("push() first argument must be a list");
    }

    auto list = args[0].asList();
    list->push_back(args[1]);
    return Value::createNil();
}

Value Interpreter::builtinPop(const std::vector<Value>& args) {
    if (args.size() != 1) {
        throw RuntimeError("pop() takes 1 argument");
    }
    if (args[0].getType() != Value::LIST) {
        throw RuntimeError("pop() argument must be a list");
    }

    auto list = args[0].asList();
    if (list->empty()) {
        throw RuntimeError("pop() from empty list");
    }

    Value result = list->back();
    list->pop_back();
    return result;
}

Value Interpreter::builtinInsert(const std::vector<Value>& args) {
    if (args.size() != 3) {
        throw RuntimeError("insert() takes 3 arguments");
    }
    if (args[0].getType() != Value::LIST) {
        throw RuntimeError("insert() first argument must be a list");
    }
    if (args[1].getType() != Value::NUMBER) {
        throw RuntimeError("insert() second argument must be a number");
    }

    auto list = args[0].asList();
    int ind = static_cast<int>(args[1].asNumber());

    if (ind < 0) {
        ind += static_cast<int>(list->size());
    }

    if (ind < 0 || ind > static_cast<int>(list->size())) {
        throw RuntimeError("insert() ind out of range");
    }

    list->insert(list->begin() + ind, args[2]);
    return Value::createNil();
}

Value Interpreter::builtinRemove(const std::vector<Value>& args) {
    if (args.size() != 2) {
        throw RuntimeError("remove() takes 2 arguments");
    }
    if (args[0].getType() != Value::LIST) {
        throw RuntimeError("remove() first argument must be a list");
    }
    if (args[1].getType() != Value::NUMBER) {
        throw RuntimeError("remove() second argument must be a number");
    }

    auto list = args[0].asList();
    int ind = static_cast<int>(args[1].asNumber());

    if (ind < 0) {
        ind += static_cast<int>(list->size());
    }

    if (ind < 0 || ind >= static_cast<int>(list->size())) {
        throw RuntimeError("remove() ind out of range");
    }

    Value result = (*list)[ind];
    list->erase(list->begin() + ind);
    return result;
}

Value Interpreter::builtinSort(const std::vector<Value>& args) {
    if (args.size() != 1) {
        throw RuntimeError("sort() takes 1 argument");
    }
    if (args[0].getType() != Value::LIST) {
        throw RuntimeError("sort() argument must be a list");
    }

    auto list = args[0].asList();

    std::sort(list->begin(), list->end(), [](const Value& a, const Value& b) {
        try {
            return (a < b).isTruth();
        }
        catch (...) {
            return a.toString() < b.toString();
        }
        });

    return Value::createNil();
}

Value Interpreter::builtinStacktrace(const std::vector<Value>& args) {
    if (args.size() != 0) {
        throw RuntimeError("stacktrace() takes no arguments");
    }

    std::vector<Value> trace;
    std::stack<std::string> temp_stack = callStack_;

    while (!temp_stack.empty()) {
        trace.push_back(Value(temp_stack.top()));
        temp_stack.pop();
    }

    std::reverse(trace.begin(), trace.end());

    return Value::createList(trace);
}