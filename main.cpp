#include <iostream>
#include <string>
#include <algorithm>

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

    ~TextDecorator() override {
        delete block_;
    }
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

    // Реализация базового метода (чтобы класс перестал быть абстрактным)
    std::string render(const std::string& text) const override {
        return block_->render(text);
    }

    // Метод с двумя аргументами для Link
    std::string render(const std::string& url, const std::string& text) const {
        return "<a href=" + url + ">" + block_->render(text) + "</a>";
    }
};

int main() {
    std::cout << "--- Пример 1: Paragraph ---" << std::endl;
    TextBlock* text_block1 = new Paragraph(new Text());
    std::cout << text_block1->render("Hello world") << std::endl;
    delete text_block1;

    std::cout << "\n--- Пример 2: Reversed ---" << std::endl;
    TextBlock* text_block2 = new Reversed(new Text());
    std::cout << text_block2->render("Hello world") << std::endl;
    delete text_block2;

    std::cout << "\n--- Пример 3: Link ---" << std::endl;
    Link* link_block = new Link(new Text());
    std::cout << link_block->render("netology.ru", "Hello world") << std::endl;
    delete link_block;

    std::cout << "\n--- Бонус: Комбинирование ---" << std::endl;
    TextBlock* combined = new Paragraph(new Reversed(new Text()));
    std::cout << combined->render("Hello world") << std::endl;
    delete combined;

    return 0;
}