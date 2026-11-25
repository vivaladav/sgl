#pragma once

#include "Cursor.h"

namespace sgl
{
namespace graphic
{

class Texture;

class DummyCursor : public Cursor
{
public:
    void Render() override;
};

} // namespace graphic
} // namespace sgl
