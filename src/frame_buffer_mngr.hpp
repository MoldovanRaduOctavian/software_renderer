#pragma once

#include <algorithm>
#include <cstdint>
#include <cstdlib>
#include <cstring>

#include "vec.hpp"

class FrameBufferMngr {

private:

    const uint32_t _width;
    const uint32_t _height;
    const uint32_t _bytes_per_pixel;
    uint8_t * _frame_buffer;

public:

    FrameBufferMngr(const uint32_t width, const uint32_t height, const uint32_t bytes_per_pixel) 
        : _width(width),
        _height(height),
        _bytes_per_pixel(bytes_per_pixel)
    {
        _frame_buffer = new uint8_t[_width * _height * _bytes_per_pixel];
        std::memset(_frame_buffer, 0xff, sizeof(uint8_t) * _width * _height * _bytes_per_pixel);
    }

    ~FrameBufferMngr() {
        delete[] _frame_buffer;
    }

#if 0

    const uint8_t * get_frame_buffer() const {
        return _frame_buffer;
    }
#endif

    uint8_t * get_frame_buffer() {
        return _frame_buffer;
    }
    
    void draw_line(Vec2 && a, Vec2 && b, Vec3 && color);

private:

    uint32_t _cnvt_to_width(float x_coord) const {
        float clamp_x_coord = std::clamp(x_coord, -1.0f, 1.0f);
        return (uint32_t)((1.0f + x_coord) * (_width / 2.0f));
    }

    uint32_t _cnvt_to_height(float y_coord) const {
        float clamp_y_coord = std::clamp(y_coord, -1.0f, 1.0f);
        return (uint32_t)((1.0f - y_coord) * (_height / 2.0f));
    }

    uint8_t _cnvt_to_u8_color(float color) {
        float clamp_color = std::clamp(color, 0.0f, 1.0f);
        return (uint8_t)(color * 0xff);
    }

    void _set_buff_pixel(uint32_t row_idx, uint32_t col_idx, uint8_t rgb[3]) {
        std::memcpy(&_frame_buffer[row_idx * _width + col_idx], rgb, _bytes_per_pixel);
    }

    void _draw_line_high(int32_t x0, int32_t y0, int32_t x1, int32_t y1, uint8_t rgb[3]);
    void _draw_line_low(int32_t x0, int32_t y0, int32_t x1, int32_t y1, uint8_t rgb[3]);

};


