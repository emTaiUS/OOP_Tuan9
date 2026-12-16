#include <iostream>
#include <memory>
#include <string>

// ---------- Strategy ----------
class DrawStrategy {
public:
    virtual ~DrawStrategy() = default;
    virtual void draw(int width, int height, char ch) const = 0;
};

// Vẽ đặc: tô kín toàn bộ hình chữ nhật
class SolidStrategy : public DrawStrategy {
public:
    void draw(int width, int height, char ch) const override {
        for (int i = 0; i < height; ++i) {
            std::cout << std::string(width, ch) << '\n';
        }
    }
};

// Vẽ rỗng: chỉ vẽ viền, phần bên trong để trống
class HollowStrategy : public DrawStrategy {
public:
    void draw(int width, int height, char ch) const override {
        for (int i = 0; i < height; ++i) {
            for (int j = 0; j < width; ++j) {
                bool onBorder = (i == 0 || i == height - 1 ||
                                 j == 0 || j == width - 1);
                std::cout << (onBorder ? ch : ' ');
            }
            std::cout << '\n';
        }
    }
};

// ---------- Context ----------
class Rectangle {
public:
    Rectangle(int width, int height, char ch,
              std::unique_ptr<DrawStrategy> strategy)
        : width_(width), height_(height), ch_(ch),
          strategy_(std::move(strategy)) {}

    void setStrategy(std::unique_ptr<DrawStrategy> strategy) {
        strategy_ = std::move(strategy);
    }

    void setChar(char ch) { ch_ = ch; }

    void draw() const {
        strategy_->draw(width_, height_, ch_);
    }

private:
    int width_;
    int height_;
    char ch_;
    std::unique_ptr<DrawStrategy> strategy_;
};

// ---------- Demo ----------
int main() {
    std::cout << "Solid '*':\n";
    Rectangle solidStar(9, 4, '*', std::make_unique<SolidStrategy>());
    solidStar.draw();

    std::cout << "\nHollow '+':\n";
    Rectangle hollowPlus(5, 5, '+', std::make_unique<HollowStrategy>());
    hollowPlus.draw();

    std::cout << "\nSolid '@':\n";
    Rectangle solidAt(8, 5, '@', std::make_unique<SolidStrategy>());
    solidAt.draw();

    std::cout << "\nHollow '-':\n";
    Rectangle hollowDash(3, 3, '-', std::make_unique<HollowStrategy>());
    hollowDash.draw();

    // Đổi kiểu vẽ lúc runtime mà không tạo lớp mới
    std::cout << "\nDoi solidStar thanh hollow, ky tu '#':\n";
    solidStar.setStrategy(std::make_unique<HollowStrategy>());
    solidStar.setChar('#');
    solidStar.draw();

    return 0;
}