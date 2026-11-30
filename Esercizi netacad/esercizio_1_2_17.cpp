#include <iostream>
#include <string>
#include <cstdlib>

int gcd(int a, int b)
{
    a = std::abs(a);
    b = std::abs(b);
    while (b != 0)
    {
        int r = a % b;
        a = b;
        b = r;
    }
    return a;
}

class Fraction {
public:
    Fraction(int numerator, int denominator);
    std::string toString();
    Fraction plus(Fraction that);
    Fraction minus(Fraction that);
    Fraction times(Fraction that);
    Fraction by(Fraction that);
private:
    void reduce();
    int numerator;
    int denominator;
};

Fraction::Fraction(int numerator, int denominator)
{
    this->numerator = numerator;
    this->denominator = denominator;
    reduce();
}

void Fraction::reduce()
{
    if (denominator < 0)
    {
        numerator = -numerator;
        denominator = -denominator;
    }
    int g = gcd(numerator, denominator);
    if (g != 0)
    {
        numerator /= g;
        denominator /= g;
    }
}

std::string Fraction::toString()
{
    int whole = numerator / denominator;
    int rest = std::abs(numerator % denominator);

    if (rest == 0) return std::to_string(whole);

    std::string frac = std::to_string(rest) + "/" + std::to_string(denominator);
    if (whole == 0) return (numerator < 0 ? "-" : "") + frac;
    return std::to_string(whole) + " " + frac;
}

Fraction Fraction::plus(Fraction that)
{
    return Fraction(numerator * that.denominator + that.numerator * denominator, denominator * that.denominator);
}

Fraction Fraction::minus(Fraction that)
{
    return Fraction(numerator * that.denominator - that.numerator * denominator, denominator * that.denominator);
}

Fraction Fraction::times(Fraction that)
{
    return Fraction(numerator * that.numerator, denominator * that.denominator);
}

Fraction Fraction::by(Fraction that)
{
    return Fraction(numerator * that.denominator, denominator * that.numerator);
}

int main()
{
    int n1, d1, n2, d2;
    char slash;

    if (!(std::cin >> n1 >> slash >> d1 >> n2 >> slash >> d2))
    {
        std::cout << "Invalid input" << std::endl;
        return 0;
    }
    if (d1 == 0 || d2 == 0)
    {
        std::cout << "Denominator cannot be 0" << std::endl;
        return 0;
    }

    Fraction a(n1, d1);
    Fraction b(n2, d2);

    std::cout << a.toString() << " + " << b.toString() << " = " << a.plus(b).toString() << std::endl;
    std::cout << a.toString() << " - " << b.toString() << " = " << a.minus(b).toString() << std::endl;
    std::cout << a.toString() << " * " << b.toString() << " = " << a.times(b).toString() << std::endl;

    if (n2 == 0)
        std::cout << a.toString() << " / " << b.toString() << " = cannot divide by 0" << std::endl;
    else
        std::cout << a.toString() << " / " << b.toString() << " = " << a.by(b).toString() << std::endl;

    return 0;
}
