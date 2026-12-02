#ifndef UNITY_H
#define UNITY_H
#include "unity.h"
#endif

#include "code.hpp"
#include <cmath>
#include <cstring>
#include <iostream>
#include <numbers>

// ============================================================
// PART 1 Tests: Shapes
// ============================================================

/// Create Circle(1), Square(2), Rectangle(2, 3).
/// Verify area() is pi, 4 and 6 (compare doubles with std::fabs(a - b) < 1e-9).
void test_shape_areas(void)
{
    Circle c(1);
    Square s(2);
    Rectangle r(2, 3);
    TEST_ASSERT_TRUE_MESSAGE(std::fabs(c.area() - std::numbers::pi) < 1e-9, "Circle area() failed");
    TEST_ASSERT_TRUE_MESSAGE(std::fabs(s.area() - 4.0) < 1e-9, "Square area() failed");
    TEST_ASSERT_TRUE_MESSAGE(std::fabs(r.area() - 6.0) < 1e-9, "Rectangle area() failed");
}

/// Create an array of three Shape* (a Circle, a Square, a Rectangle) with new.
/// Verify name() through the BASE pointer gives "Circle", "Square", "Rectangle".
/// Delete the shapes through the base pointers.
void test_shape_names_through_base_pointer(void)
{
    Shape *shapes[3] = { new Circle(1), new Square(2), new Rectangle(2, 3) };
    TEST_ASSERT_TRUE_MESSAGE(std::strcmp(shapes[0]->name().c_str(), "Circle") == 0, "Circle name() failed");
    TEST_ASSERT_TRUE_MESSAGE(std::strcmp(shapes[1]->name().c_str(), "Square") == 0, "Square name() failed");
    TEST_ASSERT_TRUE_MESSAGE(std::strcmp(shapes[2]->name().c_str(), "Rectangle") == 0, "Rectangle name() failed");
    for (Shape *shape : shapes)
    {
        delete shape;
    }
}

/// Create Square(1) and Square(2). Take two const Shape& to them.
/// Verify small < big is true, big < small is false, small < small is false.
void test_shape_operator_less(void)
{
    const Square small(1);
    const Square big(2);
    TEST_ASSERT_TRUE_MESSAGE(small < big, "Small square should be less than big square");
    TEST_ASSERT_FALSE_MESSAGE(big < small, "Big square should not be less than small square");
    TEST_ASSERT_FALSE_MESSAGE(small < small, "Square should not be less than itself");
}

/// Create Square(2) and Rectangle(1, 4): both have area 4.
/// Verify that NEITHER a < b NOR b < a is true.
void test_shape_equal_area_not_less(void)
{
    const Square s(2);
    const Rectangle r(1, 4);
    TEST_ASSERT_FALSE_MESSAGE(s < r, "Equal-area shapes should not be less than each other");
    TEST_ASSERT_FALSE_MESSAGE(r < s, "Equal-area shapes should not be less than each other");
}

// ============================================================
// PART 2 Tests: ShapeList
// ============================================================

/// Create a ShapeList. Add new Circle(1) and new Square(2) with addShape.
/// Verify both calls return 0 and length() is 2.
/// (Do NOT delete the shapes yourself: the list owns them.)
void test_list_add_and_length(void)
{
    ShapeList list;
    TEST_ASSERT_EQUAL_INT(0, list.addShape(new Circle(1)));
    TEST_ASSERT_EQUAL_INT(0, list.addShape(new Square(2)));
    TEST_ASSERT_EQUAL_INT(2, list.length());
}

/// Create a ShapeList. Call addShape(nullptr).
/// Verify it returns -1 and length() stays 0.
void test_list_add_null_guard(void)
{
    ShapeList list;
    TEST_ASSERT_EQUAL_INT(-1, list.addShape(nullptr));
    TEST_ASSERT_EQUAL_INT(0, list.length());
}

/// Add Rectangle(2, 5) (area 10), Circle(1) (area 3.14), Square(2) (area 4).
/// Call insertionSort(). Verify nameAt(0), nameAt(1), nameAt(2) are
/// "Circle", "Square", "Rectangle" and isSorted() is true.
void test_insertionSort_orders_by_area(void)
{
    ShapeList list;
    list.addShape(new Rectangle(2, 5));
    list.addShape(new Circle(1));
    list.addShape(new Square(2));
    list.insertionSort();
    TEST_ASSERT_EQUAL_STRING("Circle", list.nameAt(0).value_or("").c_str());
    TEST_ASSERT_EQUAL_STRING("Square", list.nameAt(1).value_or("").c_str());
    TEST_ASSERT_EQUAL_STRING("Rectangle", list.nameAt(2).value_or("").c_str());
    TEST_ASSERT_TRUE_MESSAGE(list.isSorted(), "List should be sorted after insertionSort");
}

/// Call insertionSort() on an EMPTY list: no crash, length() is 0.
/// Then add ONE shape and sort again: length() is 1 and nameAt(0) is unchanged.
void test_insertionSort_empty_and_single(void)
{
    ShapeList list;
    list.insertionSort();
    TEST_ASSERT_EQUAL_INT(0, list.length());

    list.addShape(new Circle(1));
    list.insertionSort();
    TEST_ASSERT_EQUAL_INT(1, list.length());
    TEST_ASSERT_EQUAL_STRING("Circle", list.nameAt(0).value_or("").c_str());
}
