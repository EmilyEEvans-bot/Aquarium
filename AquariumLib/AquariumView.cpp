/**
 * @file AquariumView.cpp
 * @author Emily Evans
 */

#include "pch.h"

#include "AquariumView.h"
#include "ids.h"

#include <wx/dcbuffer.h>

#include "FishAngel.h"
#include "FishBeta.h"
#include "FishQueen.h"

using namespace std;

void AquariumView::Initialize(wxFrame* parent)
{
    Create(parent, wxID_ANY);
    SetBackgroundStyle(wxBG_STYLE_PAINT);

    mTimer.SetOwner(this);
    mTimer.Start(FrameDuration);

    Bind(wxEVT_PAINT, &AquariumView::OnPaint, this);
    parent->Bind(wxEVT_COMMAND_MENU_SELECTED, &AquariumView::OnAddFishBetaFish, this, IDM_ADDFISHBETA);
    parent->Bind(wxEVT_COMMAND_MENU_SELECTED, &AquariumView::OnAddFishAngelFish, this, IDM_ADDFISHANGEL);
    parent->Bind(wxEVT_COMMAND_MENU_SELECTED, &AquariumView::OnAddFishQueenFish, this, IDM_ADDFISHQUEEN);
    parent->Bind(wxEVT_COMMAND_MENU_SELECTED, &AquariumView::OnFileSaveAs, this, wxID_SAVEAS);
    parent->Bind(wxEVT_COMMAND_MENU_SELECTED, &AquariumView::OnFileOpen, this, wxID_OPEN);

    Bind(wxEVT_LEFT_DOWN, &AquariumView::OnLeftDown, this);
    Bind(wxEVT_LEFT_UP, &AquariumView::OnLeftUp, this);
    Bind(wxEVT_MOTION, &AquariumView::OnMouseMove, this);
    Bind(wxEVT_LEFT_DCLICK, &AquariumView::OnDoubleClick, this);
    Bind(wxEVT_TIMER, &AquariumView::OnTimer, this);

    mStopWatch.Start();
}

void AquariumView::OnPaint(wxPaintEvent& event)
{
    wxAutoBufferedPaintDC dc(this);

    wxBrush background(*wxWHITE);
    dc.SetBackground(background);
    dc.Clear();

    // Compute the time that has elapsed
    // since the last call to OnPaint.
    auto newTime = mStopWatch.Time();
    auto elapsed = (double)(newTime - mTime) * 0.001;
    mTime = newTime;

    mAquarium.Update(elapsed);

    mAquarium.OnDraw(&dc);
}

void AquariumView::OnAddFishBetaFish(wxCommandEvent& event)
{
    auto fish = make_shared<FishBeta>(&mAquarium);
    mAquarium.Add(fish);
    Refresh();
}

void AquariumView::OnAddFishAngelFish(wxCommandEvent& event)
{
    auto fish = make_shared<FishAngel>(&mAquarium);
    mAquarium.Add(fish);
    Refresh();
}

void AquariumView::OnAddFishQueenFish(wxCommandEvent& event)
{
    auto fish = make_shared<FishQueen>(&mAquarium);
    mAquarium.Add(fish);
    Refresh();
}

void AquariumView::OnFileSaveAs(wxCommandEvent& event)
{
    wxFileDialog saveFileDialog(this, L"Save Aquarium file", L"", L"",
            L"Aquarium Files (*.aqua)|*.aqua", wxFD_SAVE|wxFD_OVERWRITE_PROMPT);
    if (saveFileDialog.ShowModal() == wxID_CANCEL)
    {
        return;
    }

    auto filename = saveFileDialog.GetPath();
    mAquarium.Save(filename);
}

void AquariumView::OnFileOpen(wxCommandEvent& event)
{
    wxFileDialog loadFileDialog(this, L"Load Aquarium file", L"", L"",
            L"Aquarium Files (*.aqua)|*.aqua", wxFD_OPEN);
    if (loadFileDialog.ShowModal() == wxID_CANCEL)
    {
        return;
    }

    auto filename = loadFileDialog.GetPath();

    mAquarium.Load(filename);
    Refresh();
}

void AquariumView::OnLeftDown(wxMouseEvent& event)
{
    mGrabbedItem  = mAquarium.HitTest(event.GetX(), event.GetY());

    if (mGrabbedItem != nullptr)
    {
        mAquarium.MoveToTop(mGrabbedItem);
    }
}

void AquariumView::OnLeftUp(wxMouseEvent& event)
{
    OnMouseMove(event);
}

void AquariumView::OnMouseMove(wxMouseEvent& event)
{
    // See if an item is currently being moved by the mouse
    if (mGrabbedItem != nullptr)
    {
        // If an item is being moved, we only continue to
        // move it while the left button is down.
        if (event.LeftIsDown())
        {
            mGrabbedItem->SetLocation(event.GetX(), event.GetY());
        }
        else
        {
            // When the left button is released, we release the
            // item.
            mGrabbedItem = nullptr;
        }

        // Force the screen to redraw
        Refresh();
    }
}

void AquariumView::OnDoubleClick(wxMouseEvent& event)
{
    mGrabbedItem  = mAquarium.DCHitTest(event.GetX(), event.GetY());

    if (mGrabbedItem != nullptr)
    {
        mAquarium.DoubleClick(mGrabbedItem);
        Refresh();
    }
}

void AquariumView::OnTimer(wxTimerEvent& event)
{
    Refresh();
}

