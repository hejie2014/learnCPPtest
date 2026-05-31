/*
A mixin (also spelled “mix-in”) is a small class that can be inherited from in order to add properties to a class. The name mixin indicates that the class is intended to be mixed into other classes, not instantiated on its own.
Mixin（也写作“mix-in”）是一种小型类，可以通过继承来为某个类添加属性。“mixin”这个名称表明该类旨在被混入其他类中，而不是单独实例化。

In the following example, the Box, Label, and Tooltip classes are mixins that we inherit from in order to create a new Button class.
在以下示例中， Box 、 Label 和 Tooltip 类是 mixin，我们通过继承它们来创建一个新的 Button 类。
*/

// h/t to reader Waldo for this example
#include <string>

struct Point2D
{
    int x{};
    int y{};
};

class Box // mixin Box class
{
public:
    void setTopLeft(Point2D point) { m_topLeft = point; }
    void setBottomRight(Point2D point) { m_bottomRight = point; }

private:
    Point2D m_topLeft{};
    Point2D m_bottomRight{};
};

class Label // mixin Label class
{
public:
    void setText(const std::string_view str) { m_text = str; }
    void setFontSize(int fontSize) { m_fontSize = fontSize; }

private:
    std::string m_text{};
    int m_fontSize{};
};

class Tooltip // mixin Tooltip class
{
public:
    void setText(const std::string_view str) { m_text = str; }

private:
    std::string m_text{};
};

class Button : public Box, public Label, public Tooltip
{
}; // Button using three mixins

int main()
{
    Button button{};
    button.Box::setTopLeft({1, 1});
    button.Box::setBottomRight({10, 10});
    button.Label::setText("Submit");
    button.Label::setFontSize(6);
    button.Tooltip::setText("Submit the form to the server");
}