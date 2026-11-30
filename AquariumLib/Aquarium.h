/**
 * @file Aquarium.h
 * @author Emily Evans
 *
 * Class describing an Aquarium
 */

#ifndef AQUARIUM_AQUARIUM_H
#define AQUARIUM_AQUARIUM_H

#include <random>

#include "Item.h"

/**
 * Class describing an Aquarium */
class Aquarium
{
private:
    std::unique_ptr<wxBitmap> mBackground;  ///< Background image to use

    /// All of the items to populate our aquarium
    std::vector<std::shared_ptr<Item>> mItems;

    /// Random number generator
    std::mt19937 mRandom;

    /**
     * Handle a node of type item.
     * @param node XML node
     */
    void XmlItem(wxXmlNode *node);

public:

    /**
     * Aquarium Constructor
     */
    Aquarium();

    /**
     * Draw the aquarium
     * @param dc The device context to draw on
     */
    void OnDraw(wxDC *dc);

    /**
     * Add an item to the aquarium
     * @param item New item to add
     */
    void Add(std::shared_ptr<Item> item);

    /**
     * Test an x,y click location to see if it clicked
     * on some item in the aquarium.
     * @param x X location in pixels
     * @param y Y location in pixels
     * @returns Pointer to item we clicked on or nullptr if none.
    */
    std::shared_ptr<Item> HitTest(int x, int y);

    /**
     * Test an x,y click location to see if it clicked
     * on some item in the aquarium.
     * @param x X location in pixels
     * @param y Y location in pixels
     * @returns Pointer to item we clicked on or nullptr if none.
    */
    std::shared_ptr<Item> DCHitTest(int x, int y);

    /**
     * Move an item to the top of the aquarium
     * @param item New item to add
     */
    void MoveToTop(std::shared_ptr<Item> item);

    /**
     * Handle double-click logic
     * @param item New item to add
     */
    void DoubleClick(std::shared_ptr<Item> item);

    /**
     * Save the aquarium as a .aqua XML file.
     * Open an XML file and stream the aquarium data to it.
     *
     * @param filename The filename of the file to save the aquarium to
     */
    void Save(const wxString &filename);

    /**
     * Load the aquarium from a .aqua XML file.
     *
     * Opens the XML file and reads the nodes, creating items as appropriate.
     *
     * @param filename The filename of the file to load the aquarium from.
     */
    void Load(const wxString &filename);

    /**
     * Clear the aquarium data.
     *
     * Deletes all known items in the aquarium.
     */
    void Clear();

    /**
     * Handle updates for animation
     * @param elapsed The time since the last update
     */
    void Update(double elapsed);

    /**
     * Get the random number generator
     * @return Pointer to the random number generator
     */
    std::mt19937 &GetRandom() {return mRandom;}

    /**
     * Get the width of the aquarium
     * @return Aquarium width in pixels
     */
    int GetWidth() const { return mBackground->GetWidth(); }

    /**
     * Get the height of the aquarium
     * @return Aquarium height in pixels
     */
    int GetHeight() const { return mBackground->GetHeight(); }
};


#endif //AQUARIUM_AQUARIUM_H
