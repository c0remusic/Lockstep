#pragma once

#include <cstdlib>

// The tests set their environment with the Microsoft runtime's _putenv_s, an empty value removing the variable: the
// same elsewhere
#ifndef _WIN32
inline int _putenv_s(const char* _name, const char* _value)
{
	return *_value ? setenv(_name, _value, 1) : unsetenv(_name);
}
#endif
