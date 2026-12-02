/* Minimal AP_Math interface used by AP_JSON.cpp. */
#pragma once

#include <cfloat>
#include <cmath>
#include <new>

#define AP_MATH_ALLOW_DOUBLE_FUNCTIONS 1
#define NEW_NOTHROW new(std::nothrow)

inline bool is_zero(const double value)
{
    return fabs(value) < FLT_EPSILON;
}
