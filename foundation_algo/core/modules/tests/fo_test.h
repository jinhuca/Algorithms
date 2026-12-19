#pragma once

// Bridge between the foundation property tests and MSVC's Native Unit Test framework.
// Each test_<m>.cpp includes this, keeps using CHECK(...), and defines its body as a
// void fo_check::<m>() that the runner (fo_tests.cpp) calls from a TEST_METHOD.
//
// We deliberately do NOT `import std;` in the test TUs: it clashes with <CppUnitTest.h>
// (which pulls in <sstream>, <vector>, …). Instead the std facilities the suite uses are
// included here, and the TUs still `import algorithms.foundation.<module>;` so they exercise the real module
// build. A failing CHECK throws (Assert), so a test method stops at the first failure and
// reports the condition text.
#include <CppUnitTest.h>

#include <cstddef>
#include <cstdio>
#include <functional>
#include <random>
#include <utility>
#include <vector>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

#define CHECK(cond) Assert::IsTrue(static_cast<bool>(cond), _CRT_WIDE(#cond))
