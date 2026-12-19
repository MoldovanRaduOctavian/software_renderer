#include "frame_buffer_mngr.hpp"

#include <cstdint>


void FrameBufferMngr::_draw_line_low(int32_t x0, int32_t y0, int32_t x1, int32_t y1, uint8_t rgb[3]) {
    int32_t dx = x1 - x0;
    int32_t dy = y1 - y0;
    int32_t yi = 1;

    if (dy < 0) {
        yi = -1;
        dy = -dy;
    }

    int32_t d = 2 * dy - dx;
    int32_t y = y0;
    int32_t x = x0;

    for (; x <= x1; ++x) {
        
        _set_buff_pixel(y, x, rgb);
        if ( d > 0 ) {
            y += yi;
            d += 2 * (dy - dx);
        }
        else {
            d += 2 * dy;
        }
    }

}

void FrameBufferMngr::_draw_line_high(int32_t x0, int32_t y0, int32_t x1, int32_t y1, uint8_t rgb[3]) {
    int32_t dx = x1 - x0;
    int32_t dy = y1 - y0;
    int32_t xi = 1;

    if (dx < 0) {
        xi = -1;
        dx = -dx;
    }

    int32_t d = 2 * dx - dy;
    int32_t y = y0;
    int32_t x = x0;

    for (; y <= y1; ++y) {

        _set_buff_pixel(y, x, rgb);
        if ( d > 0 ) {
            x += xi;
            d += 2 * (dx - dy);
        }
        else {
            d += 2 * dx;
        }
    }

}

void FrameBufferMngr::draw_line(Vec2 && a, Vec2 && b, Vec3 && color) {
    uint32_t x0_idx = _cnvt_to_width(a.x);
    uint32_t y0_idx = _cnvt_to_width(a.y);
    uint32_t x1_idx = _cnvt_to_width(b.x);
    uint32_t y1_idx = _cnvt_to_width(b.y);

    int32_t x_diff = std::abs((int32_t)x1_idx - (int32_t)x0_idx);
    int32_t y_diff = std::abs((int32_t)y1_idx - (int32_t)y0_idx);

    uint8_t rgb[] = {
        _cnvt_to_u8_color(color.x),
        _cnvt_to_u8_color(color.y),
        _cnvt_to_u8_color(color.z)
    };

    if (y_diff < x_diff) {
        if (x0_idx > x1_idx) {
            _draw_line_low(x1_idx, y1_idx, x0_idx, y0_idx, rgb);
        }
        else {
            _draw_line_low(x0_idx, y0_idx, x1_idx, y1_idx, rgb);
        }
    }
    else {
        if (y0_idx > y1_idx) {
            _draw_line_high(x1_idx, y1_idx, x0_idx, y0_idx, rgb);
        }
        else {
            _draw_line_high(x0_idx, y0_idx, x1_idx, y1_idx, rgb);
        }
    }

}


