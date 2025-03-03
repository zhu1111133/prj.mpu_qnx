/// @copyright Copyright (C) 2007-2021 Robert Bosch GmbH. All rights reserved.
/// The reproduction, distribution and utilization of this file as well as the
/// communication of its contents to others without express authorization is
/// prohibited. Offenders will be held liable for the payment of damages. All
/// rights reserved in the event of the grant of a patent, utility model or design.
///
/// @file


#ifndef RB_VFC_RECT_HPP_INCLUDED
#define RB_VFC_RECT_HPP_INCLUDED

#include "vfc/core/vfc_types.hpp"            // used for int32_t
#include "vfc/core/vfc_type_traits.hpp"

namespace vfc
{    // namespace vfc opened

    //=========================================================================
    /// @class CPoint
    /// @brief The CPoint structure defines the integer x- and y-coordinates of a
    /// 2d point.
    ///
    /// @author zvh2hi
    /// @ingroup vfc_group_core_types
    //=========================================================================

    class    CPoint
    {
    public:
        /// @brief default c'tor, initializes x and y member variables with zero
        ///
        /// @dspec{1595}     The SW component "vfc" shall create a new point instance.
        /// @dsphinx{CPoint - default constructor, FUNC_SW_VFC_C_POINT_DEFAULT_CONSTRUCTOR, closed, REQ_SW_VFC_POINT}
        CPoint (void);

        /// @brief c'tor, initializes x and y member variables
        ///
        /// @dspec{755}     The SW component "vfc" shall create a point instance where the x
        ///                 coordinate will be set to the given x value and the y coordinate will
        ///                 be set to the given y value.
        /// @dsphinx{CPoint - parametrized constructor, FUNC_SW_VFC_C_POINT_PARAMETRIZED_CONSTRUCTOR, closed, REQ_SW_VFC_POINT}
        /// @param f_x_i32 value for x-axis
        /// @param f_y_i32 value for y-axis
        CPoint (int32_t f_x_i32, int32_t f_y_i32);

        /// @brief offsets CPoint by adding specified position
        /// @dspec{1229}     The SW component "vfc" shall add the coordinates of two given points
        ///                  and write the added coordinates to the first given point.
        /// @dsphinx{CPoint - addition assignment operator, FUNC_SW_VFC_C_POINT_ADDITION_ASSIGNMENT_OPERATOR, closed, REQ_SW_VFC_POINT}
        /// @param f_rhs CPoint instance that will be added to this
        /// @return reference to modified CPoint
        CPoint& operator += (const CPoint& f_rhs);

        /// offsets CPoint by subtracting specified position
        /// @dspec{1228}     The SW component "vfc" shall subtract the coordinates of the second
        ///                  given point from the first given point and write the subtracted coordinates
        ///                  to the first given point.
        /// @dsphinx{CPoint - subtraction assignment operator, FUNC_SW_VFC_C_POINT_SUBTRACTION_ASSIGNMENT_OPERATOR, closed, REQ_SW_VFC_POINT}
        /// @param f_rhs CPoint instance that will be subtracted from this
        /// @return reference to modified CPoint
        CPoint& operator -= (const CPoint& f_rhs);

        /// @brief Get value of x axis
        ///
        /// @dspec{756}     The SW component "vfc" shall return the x coordinate of a given point.
        /// @dsphinx{CPoint - x(), FUNC_SW_VFC_C_POINT_X, closed, REQ_SW_VFC_POINT}
        /// @return value for x-axis
        int32_t&    x    (void)         {    return m_x;} // PRQA S 4024 # Technical debt L2 id=00c1fc163f2dcf074947-13aaa2f9c51d80ef

        /// @brief Get value of x axis. const interface
        ///
        /// @dspecref{756}
        /// @return value for x-axis
        int32_t     x    (void) const   {    return m_x;}

        /// @brief Get value of y axis
        ///
        /// @dspec{1964}     The SW component "vfc" shall return the y coordinate of a given point.
        /// @dsphinx{CPoint - y(), FUNC_SW_VFC_C_POINT_Y, closed, REQ_SW_VFC_POINT}
        /// @return value for y-axis
        int32_t&    y    (void)         {    return m_y;} // PRQA S 4024 # Technical debt L2 id=00c1bf813c315ff048d5-7958411921e7a181

        /// @brief Get value of y axis. const interface
        ///
        /// @dspecref{1964}
        /// @return value for y-axis
        int32_t     y    (void) const   {    return m_y;}

    private:
        int32_t m_x;    ///< x-coordinate
        int32_t m_y;    ///< y-coordinate
    };

    // traits specialization
    template<> struct THasTrivialDTor< CPoint > :true_t {};
    template<> struct THasTrivialCopy< CPoint > :true_t {};
    template<> struct THasTrivialSetZero< CPoint > :true_t {};

    /// @brief Returns the sum of two points.
    ///
    /// @dspec{1642}     The SW component "vfc" shall add the coordinates of two given points and
    ///                  return a new point instance with the resulting coordinates.
    /// @dsphinx{CPoint - addition operator, FUNC_SW_VFC_C_POINT_ADDITION_OPERATOR, closed, REQ_SW_VFC_POINT}
    /// @param f_op1 CPoint value on the left-hand-side of expression
    /// @param f_op2 CPoint value on the right-hand-side of expression
    /// @return const value CPoint of sum
    inline const CPoint operator+ (const CPoint& f_op1, const CPoint& f_op2);

    /// @brief Returns the difference of two points.
    ///
    /// @dspec{1643}     The SW component "vfc" shall subtract the coordinates of the second given
    ///                  point from the first given point and return a new point instance with the
    ///                  resulting coordinates.
    /// @dsphinx{CPoint - subtraction operator, FUNC_SW_VFC_C_POINT_SUBTRACTION_OPERATOR, closed, REQ_SW_VFC_POINT}
    /// @param f_op1 CPoint value on the left-hand-side of expression
    /// @param f_op2 CPoint value on the right-hand-side of expression
    /// @return const value CPoint of difference
    inline const CPoint operator- (const CPoint& f_op1, const CPoint& f_op2);

    //=========================================================================
    /// @class CSize
    /// @brief The CSize class implements a relative coordinate or extent (for example the
    /// width and height of a rectangle).
    ///
    /// @sa CRect
    /// @author zvh2hi
    /// @ingroup vfc_group_core_types
    //=========================================================================

    class    CSize
    {
    public:

        /// @brief default c'tor, initializes cx and cy member variables with zero
        ///
        /// @dspec{1639}     The SW component "vfc" shall create and return a size instance where
        ///                  both dimensions are zero.
        /// @dsphinx{CSize - default constructor, FUNC_SW_VFC_C_SIZE_DEFAULT_CONSTRUCTOR, closed, REQ_SW_VFC_SIZE}
        CSize    (void);

        /// @brief c'tor, initializes cx and cy member variables
        ///
        /// @dspec{799}     The SW component "vfc" shall create and return a size instance
        ///                 from two given values which represent the x and y dimensions.
        /// @dsphinx{CSize - parametrized constructor, FUNC_SW_VFC_C_SIZE_PARAMETRIZED_CONSTRUCTOR, closed, REQ_SW_VFC_SIZE}
        /// @param f_cx_i32 value for width
        /// @param f_cy_i32 value for height
        CSize    (int32_t f_cx_i32, int32_t f_cy_i32);

        /// @brief Adds a size to CSize.
        ///
        /// @dspec{1309}     The SW component "vfc" shall add two given size instances component-wise
        ///                  and store the resulting dimension in the first given instance.
        /// @dsphinx{CSize - addition assignment operator, FUNC_SW_VFC_C_SIZE_ADDITION_ASSIGNMENT_OPERATOR, closed, REQ_SW_VFC_SIZE}
        /// @param f_rhs CSize instance that will be added to this
        /// @return reference to modified CSize
        CSize& operator += (const CSize& f_rhs);

        /// @brief Subtracts a size from CSize.
        ///
        /// @dspec{1308}     The SW component "vfc" shall subtract from the first given size
        ///                  instance another given size instance component-wise and store the
        ///                  resulting dimensions in the first given instance.
        /// @dsphinx{CSize - subtraction assignment operator, FUNC_SW_VFC_C_SIZE_SUBTRACTION_ASSIGNMENT_OPERATOR, closed, REQ_SW_VFC_SIZE}
        /// @param f_rhs CSize instance that will be subtracted to this
        /// @return reference to modified CSize
        CSize& operator -= (const CSize& f_rhs);

        /// @brief Get value of x axis
        ///
        /// @dspec{1307}     The SW component "vfc" shall return the size dimension parameters
        ///                  of a given size instance by means of cx and cy.
        /// @dsphinx{CSize - cx(), FUNC_SW_VFC_C_SIZE_CX, closed, REQ_SW_VFC_SIZE}
        /// @return value by reference for x-axis
        int32_t&    cx  (void)          {   return m_cx;} // PRQA S 4024 # Technical debt L2 id=00c1ad30b5e52a5c4491-2efdb2b8c1e0bb99

        /// @brief Get value of x axis. const interface
        ///
        /// @dspecref{1307}
        /// @return value for x-axis
        int32_t     cx  (void)  const   {   return m_cx;}

        /// @brief Get value of y axis
        ///
        /// @dspecref{1307}
        /// @dsphinx{CSize - cy(), FUNC_SW_VFC_C_SIZE_CY, closed, REQ_SW_VFC_SIZE}
        /// @return value by reference for y-axis
        int32_t&    cy  (void)          {   return m_cy;} // PRQA S 4024 # Technical debt L2 id=00c13dacbef185264408-3ffa80d34dfa719f

        /// @brief Get value of y axis. const interface
        /// 
        /// @dspecref{1307}
        /// @return value for y-axis
        int32_t     cy  (void)  const   {   return m_cy;}

    private:
        int32_t m_cx;    ///< extent in x-direction
        int32_t m_cy;    ///< extent in y-direction
    };

    // traits specialization
    template<> struct THasTrivialDTor< CSize > :true_t {};
    template<> struct THasTrivialCopy< CSize > :true_t {};
    template<> struct THasTrivialSetZero< CSize > :true_t {};

    /// @brief Returns the sum of two sizes.
    /// 
    /// @dspec{1640}     The SW component "vfc" shall add two given size instances
    ///                  component-wise and return a new size instance with the resulting dimensions.
    /// @dsphinx{CSize - addition operator, FUNC_SW_VFC_C_SIZE_ADDITION_OPERATOR, closed, REQ_SW_VFC_SIZE}
    /// @param f_op1 CPoint value on the left-hand-side of expression
    /// @param f_op2 CPoint value on the right-hand-side of expression
    /// @return const value CSize of sum
    inline const CSize operator+ (const CSize& f_op1, const CSize& f_op2);

    /// @brief Returns the difference of two sizes.
    ///
    /// @dspec{1641}     The SW component "vfc" shall subtract from the first given size
    ///                  instance another given size instance component-wise and return a
    ///                  new size instance with the resulting dimensions.
    /// @dsphinx{CSize - subtraction operator, FUNC_SW_VFC_C_SIZE_SUBTRACTION_OPERATOR, closed, REQ_SW_VFC_SIZE}
    /// @param f_op1 CPoint value on the left-hand-side of expression
    /// @param f_op2 CPoint value on the right-hand-side of expression
    /// @return const value CSize of difference
    inline const CSize operator- (const CSize& f_op1, const CSize& f_op2);

    //=========================================================================
    /// @class CRect
    /// @brief A CRect defines the coordinates of the (inside) upper-left and (outside)
    /// lower-right corners of a rectangle.
    /// Keep in mind that the upper left corner is inside the rectangle, while
    /// the lower right is 1 pixel to the right and below the last pixel in the
    /// rectangle and therefore outside of the rectangle area.
    /// @par
    /// @image html core-rect.png
    ///
    /// When specifying a CRect, you must be careful to construct it so that it
    /// is normalized in other words, such that the value of the left coordinate
    /// is less than the right and the top is less than the bottom.
    /// For example, a top left of (10,10) and bottom right of (20,20) defines a
    /// normalized rectangle but a top left of (20,20) and bottom right of (10,10)
    /// defines a non-normalized rectangle.
    /// If the rectangle is not normalized, many CRect member functions may
    /// return incorrect results.
    /// Especially an `isEmpty()` for a not normalized CRect will return true, as
    /// a not normalized rect is interpreted as "not existing" aka "a hole".
    /// Before you call a function that requires normalized rectangles, you can
    /// normalize non-normalized rectangles by calling the `normalize()` function.
    /// @sa
    /// - CPoint
    /// - CSize
    /// @author zvh2hi
    /// @ingroup vfc_group_core_types
    //=========================================================================

    class    CRect
    {
    public:
        /// @brief default, c'tor - sets top-left to origin and width and height to zero.
        ///
        /// @dspec{1599}     The SW component "vfc" shall create a new rectangle instance
        ///                  with zero origin coordinates and zero height and width.
        /// @dsphinx{CRect - default constructor, FUNC_SW_VFC_C_RECT_DEFAULT_CONSTRUCTOR, closed, REQ_SW_VFC_RECT}
        CRect   (void);

        /// @brief constructs CRect with top-left corner and specified extent.
        ///
        /// @dspec{766}     The SW component "vfc" shall create a rectangle instance with a
        ///                 given left position, a given top position, a given width and a given height.
        /// @dsphinx{CRect - parametrized constructor with positions and dimensions, FUNC_SW_VFC_C_RECT_FOUR_ARGS_PARAMETRIZED_CONSTRUCTOR, closed, REQ_SW_VFC_RECT}
        /// @param  f_left      Specifies the left position of CRect.
        /// @param  f_top       Specifies the top of CRect.
        /// @param  f_width     Specifies the extent in x-direction.
        /// @param  f_height    Specifies the extent in y-direction.

        CRect   (   int32_t f_left,     int32_t f_top,
                    int32_t f_width,    int32_t f_height);

        /// @brief constructs CRect with top-left corner and specified extent.
        ///
        /// @dspec{767}     The SW component "vfc" shall create a rectangle instance with a
        ///                 given point and size.
        /// @dsphinx{CRect - parametrized constructor with point and size, FUNC_SW_VFC_C_RECT_PARAMETRIZED_CONSTRUCTOR_WITH_POINT_AND_SIZE, closed, REQ_SW_VFC_RECT}
        /// @param  f_topLeft   Specifies the origin point for the rectangle.
        ///                     Corresponds to the top-left corner.
        /// @param  f_size      Specifies the displacement from the top-left
        ///                     corner to the bottom-right corner.

        CRect   (   const CPoint& f_topLeft, const CSize& f_size);

        /// @brief constructs CRect with top-left (inside) and bottom-right (outside) corners.
        ///
        /// @dspec{1248}     The SW component "vfc" shall create a rectangle instance from
        ///                  a given point that specifies the top left corner and a given point
        ///                  that specifies the bottom right corner of the rectangle.
        /// @dsphinx{CRect - parametrized constructor with two corner points, FUNC_SW_VFC_C_RECT_PARAMETRIZED_CONSTRUCTOR_WITH_TWO_POINTS, closed, REQ_SW_VFC_RECT}
        /// @param  f_topLeft       Specifies the top-left (inside) position
        ///                         of CRect.
        /// @param  f_bottomRight   Specifies the bottom-right (outside)
        ///                         position of CRect.

        CRect   (   const CPoint&   f_topLeft, const CPoint&   f_bottomRight);

        /// @brief returns the left position (inside) of CRect (read only).
        ///
        /// @dspec{1247}     The SW component "vfc" shall return the positional parameters
        ///                  of a given rectangle by means of left, top, right, bottom.
        /// @dsphinx{CRect - left(), FUNC_SW_VFC_C_RECT_LEFT, closed, REQ_SW_VFC_RECT}
        /// @return value of the left position
        int32_t     left    (void)  const   {    return m_left;}

        /// @brief returns the left position (inside) of CRect (read/write).
        /// 
        /// @dspecref{1247}
        /// @return value by reference of the left position
        int32_t&    left    (void)          {    return m_left;} // PRQA S 4024 # Technical debt L2 id=00c1d9c7b318e0184d86-bccd273ee9d0e5e4

        /// @brief returns the top (inside) of CRect (read only).
        ///
        /// @dspecref{1247}
        /// @dsphinx{CRect - top(), FUNC_SW_VFC_C_RECT_TOP, closed, REQ_SW_VFC_RECT}
        /// @return value of the top position
        int32_t     top     (void)  const   {    return m_top;}

        /// @brief returns the top (inside) of CRect (read/write).
        ///
        /// @dspecref{1247}
        /// @return value by reference of the top position
        int32_t&    top     (void)          {    return m_top;} // PRQA S 4024 # Technical debt L2 id=00c144a5ecaa1946451c-78a865783a96e8cd

        /// @brief returns the width of CRect (read only).
        ///
        /// @dspec{1245}     The SW component "vfc" shall return the values of the dimension
        ///                  parameters of a given rectangle by means of width, and height.
        /// @dsphinx{CRect - width(), FUNC_SW_VFC_C_RECT_WIDTH, closed, REQ_SW_VFC_RECT}
        /// @return value of the width
        int32_t     width   (void) const   {    return m_width;}

        /// @brief returns the width of CRect (read/write).
        /// 
        /// @dspecref{1245}
        /// @return value by reference of the width
        int32_t&    width   (void)         {    return m_width;} // PRQA S 4024 # Technical debt L2 id=00c17b416cc0e271453b-85d160491a82c2ae

        /// @brief returns the height of CRect (read only).
        /// 
        /// @dspecref{1245}
        /// @dsphinx{CRect - height(), FUNC_SW_VFC_C_RECT_HEIGHT, closed, REQ_SW_VFC_RECT}
        /// @return value of the height
        int32_t     height  (void)  const   {    return m_height;}

        /// @brief returns the height of CRect (read/write).
        /// 
        /// @dspecref{1245}
        /// @return value by reference of the height
        int32_t&    height  (void)          {    return m_height;} // PRQA S 4024 # Technical debt L2 id=00c1ef729018328c425a-533738cf069ecaa3

        /// @brief returns the top-left position of the rect.
        /// 
        /// @dspec{1633}     The SW component "vfc" shall return the corner points of the
        ///                  rectangle by means of topLeft and bottomRight.
        /// @dsphinx{CRect - topLeft(), FUNC_SW_VFC_C_RECT_TOP_LEFT, closed, REQ_SW_VFC_RECT}
        /// @return value of the top-left position
        CPoint      topLeft     (void)  const;

        /// @brief returns the bottom-right position of the rect.
        /// 
        /// @dspecref{1633}
        /// @dsphinx{CRect - bottomRight(), FUNC_SW_VFC_C_RECT_BOTTOM_RIGHT, closed, REQ_SW_VFC_RECT}
        /// @return value by reference of the bottom-right position
        CPoint      bottomRight (void)  const;

        /// @brief returns the centerpoint C((right+left)/2,(bottom+top)/2) of the
        /// rectangle.
        ///
        /// @dspec{1246}     The SW component "vfc" shall return the point at the center position.
        /// @dsphinx{CRect - center(), FUNC_SW_VFC_C_RECT_CENTER, closed, REQ_SW_VFC_RECT}
        /// @return value of the centerpoint
        CPoint      center  (void)  const;

        /// @brief returns the right position (outside) of CRect.
        ///
        /// @dspecref{1247}
        /// @dsphinx{CRect - right(), FUNC_SW_VFC_C_RECT_RIGHT, closed, REQ_SW_VFC_RECT}
        /// @return value of the right position
        int32_t     right   (void)  const   {   return m_left+m_width;}

        /// @brief returns the bottom (outside) of CRect.
        ///
        /// @dspecref{1247}
        /// @dsphinx{CRect - bottom(), FUNC_SW_VFC_C_RECT_BOTTOM, closed, REQ_SW_VFC_RECT}
        /// @return value of the bottom position
        int32_t     bottom  (void)  const   {   return m_top+m_height;}

        /// @brief returns the size of the rect.
        /// 
        /// @dspec{1634}     The SW component "vfc" shall return the Size instance describing
        ///                  the dimensions of a given rectangle.
        /// @dsphinx{CRect - size(), FUNC_SW_VFC_C_RECT_SIZE, closed, REQ_SW_VFC_RECT}
        /// @return value of the size
        CSize       size    (void)  const;

        /// @brief returns the rect's area area = width*height.
        /// Do not use area() to check if the rect is valid.
        /// 
        /// @dspec{1244}     The SW component "vfc" shall compute and return the area of a
        ///                  given rectangle instance
        /// @dsphinx{CRect - area(), FUNC_SW_VFC_C_RECT_AREA, closed, REQ_SW_VFC_RECT}
        /// @return value of the area
        int32_t     area    (void)  const;

        /// @brief determines whether CRect is empty. CRect is empty if the
        /// width and/or height are 0, or if the rect is not normalized,
        /// i.e. width and/or height are negative.
        /// 
        /// @dspec{1243}     The SW component "vfc" shall return the boolean value "true" if a
        ///                  given rectangle is empty otherwise it shall return the boolean value "false".
        /// @dsphinx{CRect - isEmpty(), FUNC_SW_VFC_C_RECT_IS_EMPTY, closed, REQ_SW_VFC_RECT}
        /// @return `true` to indicate rect is empty and `false` otherwise.
        bool    isEmpty     (void)  const;

        /// @brief determines whether the specified rect lies inside this rect,
        /// identical coordinates are treated as inside.
        /// 
        /// @dspec{1242}     The SW component "vfc" shall return the boolean value "true" if a
        ///                  given rectangle contains another given rectangle or point otherwise
        ///                  it shall return the boolean value "false".
        /// @dsphinx{CRect - contains() rect, FUNC_SW_VFC_C_RECT_CONTAINS_RECT, closed, REQ_SW_VFC_RECT}
        /// @param f_otherRect Specifies the TRect instance
        /// @return `true` to indicate rect contains rect and `false` otherwise.
        bool    contains    (const CRect& f_otherRect)  const;

        /// @brief determines whether the specified point lies inside or outside
        /// of this rect.
        /// 
        /// @dspecref{1242}
        /// @dsphinx{CRect - contains() point, FUNC_SW_VFC_C_RECT_CONTAINS_POINT, closed, REQ_SW_VFC_RECT}
        /// @param f_point Specifies the CPoint instance
        /// @return `true` to indicate rect contains point and `false` otherwise.
        bool    contains    (const CPoint& f_point)     const;

        /// @brief determines whether the specified point p(x,y) lies inside or
        /// outside of this rect.
        /// 
        /// @dspecref{1242}
        /// @dsphinx{CRect - contains() point with coordinates, FUNC_SW_VFC_C_RECT_CONTAINS_POINT_WITH_COORDINATES, closed, REQ_SW_VFC_RECT}
        /// @param  f_px Specifies the extent in x-direction.
        /// @param  f_py Specifies the extent in y-direction.
        /// @return `true` to indicate rect contains point and `false` otherwise.
        bool    contains    (int32_t f_px, int32_t f_py)    const;

        /// @brief changes the size of the rect without changing the position of the
        /// top-left corner.
        /// 
        /// @dspec{1241}     The SW component "vfc" shall resize a given rectangle to the
        ///                  given dimensions without changing it's top-left position.
        /// @dsphinx{CRect - resize() with given coordinates, FUNC_SW_VFC_C_RECT_RESIZE_WITH_COORDINATES, closed, REQ_SW_VFC_RECT}
        /// @param  f_cx Specifies the extent in x-direction.
        /// @param  f_cy Specifies the extent in y-direction.
        void    resize      (int32_t f_cx, int32_t f_cy);

        /// @brief changes the size of the rect without changing the position of the
        /// top-left corner.
        /// 
        /// @dspecref{1241}
        /// @dsphinx{CRect - resize() with `CSize`, FUNC_SW_VFC_C_RECT_RESIZE_WITH_C_SIZE, closed, REQ_SW_VFC_RECT}
        /// @param f_newSize Specifies the `CSize` instance
        void    resize      (const CSize& f_newSize);

        /// @brief Standardizes the height and width of CRect.
        /// NormalizeRect adds m_width to `m_left` and subtracts `m_with` from itself
        /// if `m_width` is less than zero.
        /// Similarly, adds m_height to m_top and subtracts `m_height` from itself
        /// if `m_height` is less than zero.
        /// This function is useful when dealing with inverted rectangles.
        ///
        /// @dspec{1240}     The SW component "vfc" shall normalize a given rectangle so that
        ///                  the value for the bottom position is greater than/equals the top value
        ///                  and the right value is greater than/equals the left value and store the
        ///                  modified parameters in the given rectangle.
        /// @dsphinx{CRect - normalize(), FUNC_SW_VFC_C_RECT_NORMALIZE, closed, REQ_SW_VFC_RECT}
        void    normalize   (void);

        /// @brief Inflate rectangle's width and height by dx units to the left and
        /// right ends of the rectangle and dy units to the top and bottom.
        ///
        /// @dspec{1239}     The SW component "vfc" shall inflate, i.e. enlarge a given rectangle
        ///                  by moving the sides by given increments away from the center.
        /// @dsphinx{CRect - inflate() with given x- and y-coordinates, FUNC_SW_VFC_C_RECT_INFLATE_WITH_COORDINATES, closed, REQ_SW_VFC_RECT}
        /// @param  f_dx    Specifies the number of units to inflate the left and
        ///                 right sides of `CRect`.
        /// @param  f_dy    Specifies the number of units to inflate the top and
        ///                 bottom of `CRect`.
        void    inflate     (   int32_t f_dx, int32_t f_dy );

        /// @brief Inflate rectangle's width and height by moving individual sides.
        /// Left side is moved to the left, right side is moved to the right,
        /// top is moved up and bottom is moved down.
        ///
        /// @dspecref{1239}
        /// @dsphinx{CRect - inflate() with given units into each direction, FUNC_SW_VFC_C_RECT_INFLATE_WITH_DIRECTION_UNITS, closed, REQ_SW_VFC_RECT}
        /// @param  f_dleft     Specifies the number of units to inflate the
        ///                     left side of `CRect`.
        /// @param  f_dtop      Specifies the number of units to inflate the
        ///                     top side of `CRect`.
        /// @param  f_dright    Specifies the number of units to inflate the
        ///                     right side of `CRect`.
        /// @param  f_dbottom   Specifies the number of units to inflate the
        ///                     bottom side of `CRect`.

        void    inflate     (   int32_t f_dleft,    int32_t f_dtop,
                                int32_t f_dright,   int32_t f_dbottom);

        /// @brief Deflate rectangle's width and height by dx units to the left and
        /// right ends of the rectangle and dy units to the top and bottom.
        ///
        /// @dspec{1238}     The SW component "vfc" shall deflate, i.e. shrink a given rectangle
        ///                  by moving the sides by given increments towards the center.
        /// @dsphinx{CRect - deflate() with given x- and y-coordinates, FUNC_SW_VFC_C_RECT_DEFLATE_WITH_COORDINATES, closed, REQ_SW_VFC_RECT}
        /// @param  f_dx    Specifies the number of units to deflate the left
        ///                 and right sides of `CRect`.
        /// @param  f_dy    Specifies the number of units to deflate the top
        ///                 and bottom of `CRect`.

        void    deflate    (    int32_t f_dx, int32_t f_dy );

        /// @brief Deflate rectangle's width and height by moving individual sides.
        /// Left side is moved to the right, right side is moved to the left,
        /// top is moved down and bottom is moved up.
        ///
        /// @dspecref{1238}
        /// @dsphinx{CRect - deflate() with given units into each direction, FUNC_SW_VFC_C_RECT_DEFLATE_WITH_DIRECTION_UNITS, closed, REQ_SW_VFC_RECT}
        /// @param  f_dleft     Specifies the number of units to deflate the
        ///                     left side of `CRect`.
        /// @param  f_dtop      Specifies the number of units to deflate the
        ///                     top side of `CRect`.
        /// @param  f_dright    Specifies the number of units to deflate the
        ///                     right side of `CRect`.
        /// @param  f_dbottom   Specifies the number of units to deflate the
        ///                     bottom side of `CRect`.

        void    deflate    (    int32_t f_dleft,    int32_t f_dtop,
                                int32_t f_dright,   int32_t f_dbottom );

        /// @brief Moves CRect by the specified offsets.
        ///
        /// @dspec{1237}     The SW component "vfc" shall move a given rectangle by given offset
        ///                  coordinate values.
        /// @dsphinx{CRect - offset(), FUNC_SW_VFC_C_RECT_OFFSET, closed, REQ_SW_VFC_RECT}
        void    offset    (int32_t f_dx, int32_t f_dy);

        /// @brief Moves CRect to the specified x- and y-coordinates.
        ///
        /// @dspec{1236}     The SW component "vfc" shall move the upper left corner of a
        ///                  given rectangle to a given absolute position.
        /// @dsphinx{CRect - moveTo() with given position, FUNC_SW_VFC_C_RECT_MOVE_TO_WITH_COORDINATES, closed, REQ_SW_VFC_RECT}
        /// @param  f_x The absolute x-coordinate for the upper-left corner
        ///             of the rectangle.
        /// @param  f_y The absolute y-coordinate for the upper-left corner
        ///             of the rectangle.
        void    moveTo    (    int32_t f_x, int32_t f_y );

        /// @brief Moves CRect to the specified x- and y-coordinates.
        ///
        /// @dspecref{1236}
        /// @dsphinx{CRect - moveTo() with `CPoint`, FUNC_SW_VFC_C_RECT_MOVE_TO_WITH_C_POINT, closed, REQ_SW_VFC_RECT}
        /// @param   f_point    A `CPoint` specifying the absolute upper-left
        ///                     corner of the rectangle.
        void    moveTo    (    const CPoint& f_point );

    private:
        int32_t m_left;
        int32_t m_top;
        int32_t m_width;
        int32_t m_height;
    };

    // traits specialization
    template<> struct THasTrivialDTor< CRect > :true_t {};
    template<> struct THasTrivialCopy< CRect > :true_t {};
    template<> struct THasTrivialSetZero< CRect > :true_t {};

    //-------------------------------------------------------------------------
    /// @brief returns a rect which is equal to the union of the two specified
    /// rectangles.
    /// The union is the smallest rectangle that contains both source
    /// rectangles.
    ///
    /// @dspec{1235}     The SW component "vfc" shall create and return the smallest rectangle
    ///                  which contains the union of two given rectangles.
    /// @dsphinx{CRect - union_rect(), FUNC_SW_VFC_C_RECT_UNION_RECT, closed, REQ_SW_VFC_RECT}
    /// @param f_op1 Object of first `CRect`
    /// @param f_op2 Object of second `CRect`
    /// @return Returns a rect which is equal to the union
    /// @sa CRect
    /// @author zvh2hi
    //-------------------------------------------------------------------------
    inline CRect union_rect(const CRect& f_op1, const CRect& f_op2);

    //-------------------------------------------------------------------------
    /// @brief Returns a rect which is equal to the intersection of the two
    /// specified rectangles.
    /// The intersection is the largest rectangle contained in both existing
    /// rectangles.
    /// If the two specified rectangles don't intersect, the resulting
    /// rectangle may become denormalized.
    /// This can be checked with `CRect::isEmpty()`.
    /// Do not use `area()` to check validity as the result from a denormalized
    /// rectangle is undetermined (might be <,>,= 0,
    /// depending on signs of width and height).
    ///
    /// @dspec{1234}     The SW component "vfc" shall create and return the largest rectangle
    ///                  which is contained in two given rectangles.
    /// @dsphinx{CRect - intersect_rect(), FUNC_SW_VFC_C_RECT_INTERSECT_RECT, closed, REQ_SW_VFC_RECT}
    /// @note always check the resulting rectangle for denormalization!
    /// @param f_op1 Object of first `CRect`
    /// @param f_op2 Object of second `CRect`
    /// @return Returns a rect which is equal to the intersection
    /// @sa CRect
    /// @author zvh2hi
    //-------------------------------------------------------------------------
    inline CRect intersect_rect(const CRect& f_op1, const CRect& f_op2);

    //-------------------------------------------------------------------------
    /// @brief returns `true` if every of the four values (top, left, width, height)
    /// of one rectangle is equal the its corresponding value in the other
    /// rectangle.
    ///
    /// @dspec{1233}     The SW component "vfc" shall return the boolean value "true" if two
    ///                  given rectangles have the same top, the same left, the same width, and
    ///                  the same height values otherwise it shall return the boolean value "false".
    /// @dsphinx{CRect - equality operator: equal to, FUNC_SW_VFC_C_RECT_EQUAL_OPERATOR, closed, REQ_SW_VFC_RECT}
    /// @param f_lhs `CRect` value on the left-hand-side of expression
    /// @param f_rhs `CRect` value on the right-hand-side of expression
    /// @return Returns `true` if rects are equal and `false` otherwise.
    /// @sa CRect
    /// @author kon3hi
    //-------------------------------------------------------------------------
    inline bool operator==(const CRect& f_lhs, const CRect& f_rhs);

    //-------------------------------------------------------------------------
    /// @brief returns `true` if any of the four values (top, left, width, height) of
    /// one of the rectangles is not equal to the corresponding value in
    /// the other rectangle.
    ///
    /// @dspec{1232}     The SW component "vfc" shall return the boolean value "false" if two given
    ///                  rectangles have the same top, the same left, the same width, and the same
    ///                  height values otherwise it shall return the boolean value "true".
    /// @dsphinx{CRect - equality operator: not equal to, FUNC_SW_VFC_C_RECT_NOT_EQUAL_OPERATOR, closed, REQ_SW_VFC_RECT}
    /// @param f_lhs `CRect` value on the left-hand-side of expression
    /// @param f_rhs `CRect` value on the right-hand-side of expression
    /// @return Returns `true` if rects are NOT equal and `false` otherwise.
    /// @sa CRect
    /// @author kon3hi
    //-------------------------------------------------------------------------
    inline bool operator!=(const CRect& f_lhs, const CRect& f_rhs);

}    // namespace vfc closed

#include "vfc/core/vfc_rect.inl"

#endif // RB_VFC_RECT_HPP_INCLUDED
