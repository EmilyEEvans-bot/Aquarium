/**
 * @file Item.h
 * @author Emily Evans
 *
 * Class describing an Item
 */

#ifndef AQUARIUM_ITEM_H
#define AQUARIUM_ITEM_H

#include <wx/xml/xml.h>

class Aquarium;

/**
 * Class describing an Item */
class Item
{
private:
    /// The aquarium this item is contained in
    Aquarium   *mAquarium;

    // Item location in the aquarium
    double  mX = 0;     ///< X location for the center of the item
    double  mY = 0;     ///< Y location for the center of the item

    /// The underlying item image
    std::unique_ptr<wxImage> mItemImage;

    /// The bitmap we can display for this item
    std::unique_ptr<wxBitmap> mItemBitmap;

    bool mMirror = false;   ///< True mirrors the item image

protected:
    /**
     * Constructor
     * @param aquarium The aquarium this item is a member of
     * @param filename the filename of the image
     */
    Item(Aquarium *aquarium, const std::wstring &filename);

public:

    /// Default constructor (disabled)
    Item() = delete;

    /// Copy constructor (disabled)
    Item(const Item &) = delete;

    /// Assignment operator
    void operator=(const Item &) = delete;

    /**
     * The X location of the item
     * @return X location in pixels
     */
    double GetX() const { return mX; }

    /**
     * The Y location of the item
     * @return Y location in pixels
     */
    double GetY() const { return mY; }

    /**
     * Set the item location
     * @param x X location in pixels
     * @param y Y location in pixels
     */
    void SetLocation(double x, double y) { mX = x; mY = y; }

    /**
     * Draw this item
     * @param dc Device context to draw on
     */
    virtual void Draw(wxDC *dc);

    /**
     * Test this item to see if it has been clicked on
     * @param x X location on the aquarium to test in pixels
     * @param y Y location on the aquarium to test in pixels
     * @return true if clicked on
     */
    virtual bool HitTest(int x, int y);

    /**
     * Test this item to see if it has been double-clicked on
     * @param x X location on the aquarium to test in pixels
     * @param y Y location on the aquarium to test in pixels
     * @return true if clicked on
     */
    virtual bool DCHitTest(int x, int y) {return false;}

    /**
     * Handle double-click logic
     * @param item New item to add
     * @param MoveDist distance to be moved
     */
    virtual void DoubleClick(std::shared_ptr<Item> item, double MoveDist);

    /**
     * Save this item to an XML node
     * @param node The parent node we are going to be a child of
     * @return wxXmlNode that we saved the item into
     */
    virtual wxXmlNode *XmlSave(wxXmlNode *node);

    /**
     * Load the attributes for an item node.
     *
     * This is the  base class version that loads the attributes
     * common to all items. Override this to load custom attributes
     * for specific items.
     *
     * @param node The Xml node we are loading the item from
     */
    void XmlLoad(wxXmlNode *node);

    /**
    * Handle updates for animation
    * @param elapsed The time since the last update
    */
    virtual void Update(double elapsed) {}

    /**
     * Get the pointer to the Aquarium object
     * @return Pointer to Aquarium object
     */
    Aquarium *GetAquarium() { return mAquarium;  }

    /**
     * Set the mirror status
     * @param m New mirror flag
     */
    void SetMirror(bool m);

    /**
     * The width of the item
     * @return width in pixels
     */
    double GetWidth() const {return mItemBitmap->GetWidth();}

    /**
     * The height of the item
     * @return height in pixels
     */
    double GetHeight() const {return mItemBitmap->GetHeight();}
};


#endif //AQUARIUM_ITEM_H
