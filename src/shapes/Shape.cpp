#include "shapes/Shape.h"

using namespace PT;

std::ostream& PT::operator<<(std::ostream& os, const Shape& s)
{
	return s.Print(os, s);
}