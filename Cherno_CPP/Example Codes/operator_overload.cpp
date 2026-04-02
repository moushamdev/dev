#include <iostream>
#include <string>

struct Vector
{
	float x, y;

	Vector(float x, float y)
		: x(x), y(y) {}

	Vector Add(const Vector &other) const
	{
		return *this + other;
		// return operator+(other);
	}

	Vector operator+(const Vector &other) const
	{
		return Vector(x + other.x, y + other.y);
	}

	Vector Multiply(const Vector &other) const
	{
		return Vector(x * other.x, y * other.y);
	}

	Vector operator*(const Vector &other) const
	{
		return Multiply(other);
	}

	bool operator==(const Vector& other) const
	{
		return x == other.x && y == other.y;
	}

	bool operator!=(const Vector& other) const
	{
		return !(*this == other);
		// return !operator==(other);
	}
};

std::ostream& operator<<(std::ostream& stream, const Vector& other)
{
	stream << other.x << ", " << other.y;
	return stream;
}

int main()
{
	Vector position(4.0f, 4.0f);
	Vector speed(0.5f, 1.5f);
	Vector powerup(1.1f, 1.1f);

	Vector result1 = position.Add(speed.Multiply(powerup));
	Vector result2 = position + speed * powerup;

	if(result1 == result2)
		std::cout << "Equal" << std::endl;
	else
		std::cout << "Not equal" << std::endl;

	std::cout << "Result1: " << result1 << std::endl;
	std::cout << "Result2: " << result2 << std::endl;

	return 0;
}
