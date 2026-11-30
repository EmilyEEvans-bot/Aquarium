/**
 * @file AquariumView.h
 * @author Emily Evans
 *
 * View class for our Aquarium
 */

#ifndef AQUARIUM_AQUARIUMVIEW_H
#define AQUARIUM_AQUARIUMVIEW_H

#include "Aquarium.h"

/**
 * View class for our aquarium */
class AquariumView : public wxWindow
{
private:
    /// An object that describes our aquarium
    Aquarium  mAquarium;

    /// Any item we are currently dragging
    std::shared_ptr<Item> mGrabbedItem;

    /// The timer that allows for animation
    wxTimer mTimer;

    /// Frame duration in milliseconds
    const int FrameDuration = 30;

    /// Stopwatch used to measure elapsed time
    wxStopWatch mStopWatch;

    /// The last stopwatch time
    long mTime = 0;

    /**
     * Paint event, draws the window.
     * @param event Paint event object
     */
    void OnPaint(wxPaintEvent& event);

public:
    /**
    * Initialize the aquarium view class.
    * @param parent The parent window for this class
    */
    void Initialize(wxFrame* parent);

    /**
     * Menu hander for Add Fish>Beta Fish
     * @param event Mouse event
     */
    void OnAddFishBetaFish(wxCommandEvent& event);

    /**
     * Menu hander for Add Fish>Angel Fish
     * @param event Mouse event
     */
    void OnAddFishAngelFish(wxCommandEvent& event);

    /**
     * Menu hander for Add Fish>Queen Fish
     * @param event Mouse event
     */
    void OnAddFishQueenFish(wxCommandEvent& event);

    /**
     * Menu hander for File>Save As
     * @param event Mouse event
     */
    void OnFileSaveAs(wxCommandEvent& event);

    /**
     * File>Open menu handler
     * @param event Menu event
     */
    void OnFileOpen(wxCommandEvent& event);

    /**
     * Handle the left mouse button down event
     * @param event
     */
    void OnLeftDown(wxMouseEvent &event);

    /**
    * Handle the left mouse button down event
    * @param event
    */
    void OnLeftUp(wxMouseEvent &event);

    /**
    * Handle the left mouse button down event
    * @param event
    */
    void OnMouseMove(wxMouseEvent &event);

    /**
    * Handle the double click mouse button down event
    * @param event
    */
    void OnDoubleClick(wxMouseEvent &event);

    /**
    * Handle the timer
    * @param event
    */
    void OnTimer(wxTimerEvent &event);
};


#endif //AQUARIUM_AQUARIUMVIEW_H
