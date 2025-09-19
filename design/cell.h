#pragma once

#include "common.h"
#include "formula.h"
#include <optional>


class Cell : public CellInterface {
public:
    Cell(Sheet& sheet);
    ~Cell();

    void Set(const std::string& text);
    void Clear();

    Value GetValue() const override;
    std::string GetText() const override;

private:

    Sheet& sheet_;

    unordered_set<Cell*> reference_on_; // ячейки  которые ссылаются  на эту 
    unordered_set<*Cell*> reference_to_; // ячейки на которые ссылается эта


    mutable std::optional<FormulaInterface::Value> cache_;

    std::unique_ptr<Impl> impl_;

//можете воспользоваться нашей подсказкой, но это необязательно.
    class Impl{
    public:
        virtual ~Impl() = default;

        virtual Value GetValue() const = 0;

        virtual std::string GetText() const = 0;
        
    };

    class EmptyImpl : public Impl{
    public:
        Value GetValue() const override {


            Value result = emptycell_;
            return result;
        }

        std::string GetText() const override {
            return emptycell_;
        }

    private:
        std::string emptycell_ = "";
    };

    class TextImpl : public Impl {
    public:
        explicit TextImpl(std::string& text):text_(text){}


        Value GetValue() const override {
            Value result;
            if (text_[0] == '\'') {
                std::string t = text_.substr(1);
                result = t;
            }
            else {
                result = text_;
            }

            return result;
        }

        std::string GetText() const override {
            return text_;
        }
    private:
        std::string text_;
    };

    class FormulaImpl : public Impl {
    public:
        explicit FormulaImpl(std::string& text) {
            try {
                formula_ = ParseFormula(text);

                Bool is_circular = sheet_.FindCircularDependency(formula_->GetReferencedCells());
                if (is_circular) {
                    throw 
                }

                cache_ = formula_->Evaluate();
                result_text_ = "=" + formula->GetExpression();
            } catch (FormulaException& e ) {
                throw e;
            }
        }

        Value GetValue() const override {
            Value result;

            if (cache_ != nullopt) {
                try {
                    result = std::get<double>(cache_);
                }
                catch (...) {
                    result = std::get<FormulaError>(cache_);
                }
            }
            else {
                cache_ = formula_->Evaluate();
                sheet_.СacheInavalidation(reference_on);
            }

            return result;
        }


        std::string GetText() const override {
            
            return result_text_;
        }

    private:
        std::string result_text_;
        FormulaInterface::Formula formula_;
        //FormulaInterface::Value result_;  
    };
};