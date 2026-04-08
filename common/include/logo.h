#pragma once

#include <battery/embed.hpp>
#include <math.h>
#include <memory>

class Logo {
protected:
    static constexpr float speed = 4.0f;
    static constexpr float smoothness = 10.0f; // lower is smoother

    float draw_x{}, draw_y{}, x{}, y{};
    float speed_x = speed, speed_y = speed;

    virtual unsigned int get_w() const = 0;
    virtual unsigned int get_h() const = 0;
public:
    virtual void update_draw(const double fps);
    virtual void update_position(const float lim_x, const float lim_y);
};