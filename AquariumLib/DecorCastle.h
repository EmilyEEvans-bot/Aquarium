/**
 * @file DecorCastle.h
 * @author Emily Evans
 *
 * Class describing a decor castle
 */

#ifndef AQUARIUM_DECORCASTLE_H
#define AQUARIUM_DECORCASTLE_H

#include "Aquarium.h"

/**
 *  Class describing a Decor Castle */
class DecorCastle : public Item
{
private:

public:
    /// Default constructor (disabled)
    DecorCastle() = delete;

    /// Copy constructor (disabled)
    DecorCastle(const DecorCastle &) = delete;

    /// Assignment operator
    void operator=(const DecorCastle &) = delete;

    /**
     * Constructor
     * @param aquarium Aquarium this castle is a member of
     */
    DecorCastle(Aquarium *aquarium);

    /**
     * Save this fish to an XML node
     * @param node The parent node we are going to be a child of
     * @return
     */
    wxXmlNode* XmlSave(wxXmlNode* node) override;
};


#endif //AQUARIUM_DECORCASTLE_H
