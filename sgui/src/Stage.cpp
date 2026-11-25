#include "sgl/sgui/Stage.h"

#include "sgl/core/event/MouseButtonEvent.h"
#include "sgl/core/event/MouseMotionEvent.h"
#include "sgl/graphic/DummyCursor.h"
#include "sgl/graphic/ModuleGraphic.h"
#include "sgl/sgui/Widget.h"

#include <algorithm>

namespace sgl
{
namespace sgui
{

Stage * Stage::mInstance = nullptr;

Stage * Stage::Create()
{
    if(!mInstance)
        mInstance = new Stage;

    return mInstance;
}

void Stage::Destroy()
{
    delete mInstance;
    mInstance = nullptr;
}

// -- cursor --
void Stage::SetCursor(graphic::Cursor * cursor, bool show)
{
    sgl::graphic::ModuleGraphic::HideSystemCursor();

    mCursorReal = cursor;

    if(show)
        ShowCursor();
    else
        HideCursor();
}

void Stage::ClearCursor()
{
    sgl::graphic::ModuleGraphic::ShowSystemCursor();

    mCursorReal = nullptr;

    HideCursor();
}

void Stage::HideCursor()
{
    mShowCursor = false;
    mRenderCursor = false;

    mCursorDummy->SetPosition(mCursor->GetX(), mCursor->GetY());

    mCursor = mCursorDummy;
}

void Stage::ShowCursor()
{
    // nothing to show
    if(mCursorReal == nullptr)
        return ;

    // copy current cursor position
    mCursorReal->SetPosition(mCursor->GetX(), mCursor->GetY());

    mShowCursor = true;

    mRenderCursor = true;
    mTimerAutohideCursor = mTimeAutohideCursor;

    mCursor = mCursorReal;
}

void Stage::CancelDeleteLater(Widget * w)
{
    auto it = std::find(mWidgetsToDelete.begin(), mWidgetsToDelete.end(), w);

    if(it != mWidgetsToDelete.end())
        mWidgetsToDelete.erase(it);
}

void Stage::DeleteLater(Widget * w)
{
    auto it = std::find(mWidgetsToDelete.begin(), mWidgetsToDelete.end(), w);

    // add only if not already added
    if(it == mWidgetsToDelete.end())
        mWidgetsToDelete.emplace_back(w);
}

void Stage::Render()
{
    if(IsVisible())
        PropagateRender();

    mCursor->Render();
}

void Stage::Update(float delta)
{
    // delete widgets scheduled for destruction
    UpdateDelete();

    // propagate update
    PropagateUpdate(delta);

    // auto- hide cursor when timer expired
    if(mAutohideCursor && mRenderCursor)
    {
        mTimerAutohideCursor -= delta;

        if(mTimerAutohideCursor < 0.f)
        {
            mRenderCursor = false;
            mCursorDummy->SetPosition(mCursor->GetX(), mCursor->GetY());
            mCursor = mCursorDummy;
        }
    }
}

Stage::Stage()
    : mCursorDummy(new graphic::DummyCursor)
    , mCursor(mCursorDummy)
{
}

Stage::~Stage()
{
    delete mCursorDummy;
}

void Stage::OnMouseButtonDown(core::MouseButtonEvent & event)
{
    PropagateMouseButtonDown(event);
}

void Stage::OnMouseButtonUp(core::MouseButtonEvent & event)
{
    PropagateMouseButtonUp(event);
}

void Stage::OnMouseMotion(core::MouseMotionEvent & event)
{
    mMouseX = event.GetX();
    mMouseY = event.GetY();

    PropagateMouseMotion(event);

    // update cursor
    mCursor->OnMouseMotion(event);

    // render it if showing it and reset auto-hide timer
    mRenderCursor = mShowCursor;
    mTimerAutohideCursor = mTimeAutohideCursor;

    if(mRenderCursor)
        mCursor = mCursorReal;
}

void Stage::OnMouseWheel(core::MouseWheelEvent & event)
{
    PropagateMouseWheel(event);
}

void Stage::OnKeyDown(core::KeyboardEvent & event)
{
    PropagateKeyDown(event);
}

void Stage::OnKeyUp(core::KeyboardEvent & event)
{
    PropagateKeyUp(event);
}

void Stage::UpdateDelete()
{
    auto it = mWidgetsToDelete.begin();

    while(!mWidgetsToDelete.empty())
    {
        Widget * w = *it;

        it = mWidgetsToDelete.erase(it);

        // delete Widget after erase because destructor will call CancelDeleteLater
        delete w;
    }
}

} // namespace sgui
} // namespace sgl
