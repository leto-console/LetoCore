#include <Graphics/Invalidation.hpp>

namespace leto::graphics
{

namespace
{
InvalidationHandler invalidation_handler = nullptr;
}

void SetInvalidationHandler(InvalidationHandler handler)
{
        invalidation_handler = handler;
}

void InvalidateRect(const Rect_i& rect)
{
        if (invalidation_handler)
                invalidation_handler(rect);
}

}
