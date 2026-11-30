/**
 * @file FishAngel.h
 * @author Emily Evans
 *
 * Class describing an angel fish
 */

#ifndef AQUARIUM_FISHANGEL_H
#define AQUARIUM_FISHANGEL_H

#include "Fish.h"
/**
 *  Class describing an Angel fish */
class FishAngel : public Fish
{
private:


public:
    /// Default constructor (disabled)
    FishAngel() = delete;

    /// Copy constructor (disabled)
    FishAngel(const FishAngel &) = delete;

    /// Assignment operator
    void operator=(const FishAngel &) = delete;

    /**
     * Constructor
     * @param aquarium Aquarium this fish is a member of
     */
    FishAngel(Aquarium *aquarium);

    /**
     * Save this fish to an XML node
     * @param node The parent node we are going to be a child of
     * @return
     */
    wxXmlNode* XmlSave(wxXmlNode* node) override;
};


#endif //AQUARIUM_FISHANGEL_H
