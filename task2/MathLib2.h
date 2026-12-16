
#pragma once

#ifdef MATHLIB2_EXPORTS
#define MATHLIB2_API __declspec(dllexport)
#else
#define MATHLIB2_API __declspec(dllimport)
#endif

extern "C" MATHLIB2_API int add(int a, int b);
extern "C" MATHLIB2_API int subtract(int a, int b);
extern "C" MATHLIB2_API int multiply(int a, int b);
extern "C" MATHLIB2_API double divide(double a, double b);
extern "C" MATHLIB2_API int modulo(int a, int b);
