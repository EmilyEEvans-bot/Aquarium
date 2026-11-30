/**
 * @file Fish.h
 * @author Emily Evans
 *
 * Class describing a fish
 */

#ifndef AQUARIUM_FISH_H
#define AQUARIUM_FISH_H

#include "Item.h"

/**
 * Base class for a fish
 * This applies to all of the fish, but not the decor
 * items in the aquarium. */
class Fish : public Item
{
private:
    /// Fish speed in the X direction
    /// in pixels per second
    double mSpeedX;

    /// Fish speed in the Y direction
    /// in pixels per second
    double mSpeedY;

protected:
    /**
     * Constructor
     * @param aquarium The aquarium we are in
     * @param filename Filename for the image we use
     */
    Fish(Aquarium *aquarium, const std::wstring &filename);

public:
    Fish() = delete;

    /// Copy constructor (disabled)
    Fish(const Fish &) = delete;

    /// Assignment operator
    void operator=(const Fish &) = delete;

    /**
     * Handle updates in time of our fish
     *
     * This is called before we draw and allows us to
     * move our fish. We add our speed times the amount
     * of time that has elapsed.
     * @param elapsed Time elapsed since the class call
     */
    void Update(double elapsed) override;

    /**
     * Save this item to an XML node
     * @param node The parent node we are going to be a child of
     * @return wxXmlNode that we saved the item into
     */
    wxXmlNode *XmlSave(wxXmlNode *node) override;

    /**
     * Set the swimming direction
     */
    void SetDirection();

    /**
     * Get the speed in the x direction
     * @return speedX
     */
    double GetSpeedX() {return mSpeedX;}

    /**
    * Get the speed in the y direction
    * @return speedY
    */
    double GetSpeedY() {return mSpeedY;}

    /**
    * Set the speed in the x direction
    * @param speedX in pixels per sec
    */
    void SetSpeedX(double speedX) {mSpeedX = speedX;}

    /**
    * Set the speed in the y direction
    * @param speedY in pixels per sec
    */
    void SetSpeedY(double speedY) {mSpeedY = speedY;}
};


#endif //AQUARIUM_FISH_H
