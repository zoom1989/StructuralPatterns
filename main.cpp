#include <iostream>
#include <string>
#include <algorithm>
#include <cstddef> // для size_t

// ==========================================
// ЗАДАНИЕ 1: ДЕКОРАТОР (Structural Patterns)
// ==========================================

class TextBlock {
public:
    virtual ~TextBlock() = default;
    virtual std::string render(const std::string& text) const = 0;
};

class Text : public TextBlock {
public:
    std::string render(const std::string& text) const override {
        return text;
    }
};

class TextDecorator : public TextBlock {
protected:
    TextBlock* block_;
public:
    explicit TextDecorator(TextBlock* block) : block_(block) {}
    ~TextDecorator() override { delete block_; }
};

class Paragraph : public TextDecorator {
public:
    explicit Paragraph(TextBlock* block) : TextDecorator(block) {}
    std::string render(const std::string& text) const override {
        return "<p>" + block_->render(text) + "</p>";
    }
};

class Reversed : public TextDecorator {
public:
    explicit Reversed(TextBlock* block) : TextDecorator(block) {}
    std::string render(const std::string& text) const override {
        std::string reversed_text = block_->render(text);
        std::reverse(reversed_text.begin(), reversed_text.end());
        return reversed_text;
    }
};

class Link : public TextDecorator {
public:
    explicit Link(TextBlock* block) : TextDecorator(block) {}

    std::string render(const std::string& text) const override {
        return block_->render(text);
    }
    std::string render(const std::string& url, const std::string& text) const {
        return "<a href=" + url + ">" + block_->render(text) + "</a>";
    }
};

// ==========================================
// ЗАДАНИЕ 2: ЗАМЕСТИТЕЛЬ (Прокси)
// ==========================================

class VeryHeavyDatabase {
public:
    virtual ~VeryHeavyDatabase() = default;
    virtual std::string GetData(const std::string& key) const {
        return "value";
    }
};

class OneShotDB : public VeryHeavyDatabase {
private:
    VeryHeavyDatabase* real_object_;
    size_t shots_;

public:
    explicit OneShotDB(VeryHeavyDatabase* real_object, size_t shots = 1)
        : real_object_(real_object), shots_(shots) {
    }

    std::string GetData(const std::string& key) const override {
        // Так как метод константный (const), а мы меняем shots_,
        // нам нужно сделать shots_ изменяемым (mutable)
        if (shots_ > 0) {
            const_cast<OneShotDB*>(this)->shots_--; // хак для изменения в const методе
            return real_object_->GetData(key);
        }
        else {
            return "error";
        }
    }
};

// ==========================================
// ПРОВЕРКА ВСЕХ ЗАДАНИЙ
// ==========================================
int main() {
    std::cout << "=== Задание 1: Декораторы ===" << std::endl;
    TextBlock* text_block1 = new Paragraph(new Text());
    std::cout << text_block1->render("Hello world") << std::endl;
    delete text_block1;

    TextBlock* text_block2 = new Reversed(new Text());
    std::cout << text_block2->render("Hello world") << std::endl;
    delete text_block2;

    Link* link_block = new Link(new Text());
    std::cout << link_block->render("netology.ru", "Hello world") << std::endl;
    delete link_block;

    TextBlock* combined = new Paragraph(new Reversed(new Text()));
    std::cout << combined->render("Hello world") << std::endl;
    delete combined;

    std::cout << "\n=== Задание 2: Заместитель ===" << std::endl;
    auto real_db = VeryHeavyDatabase();
    auto limit_db = OneShotDB(std::addressof(real_db), 2);

    std::cout << limit_db.GetData("key") << std::endl;
    std::cout << limit_db.GetData("key") << std::endl;
    std::cout << limit_db.GetData("key") << std::endl; // Здесь должно быть error

    return 0;
}