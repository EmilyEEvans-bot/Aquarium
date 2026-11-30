/**
 * @file FishQueen.h
 * @author Emily Evans
 *
 * Class describing a queen fish
 */

#ifndef AQUARIUM_FISHQUEEN_H
#define AQUARIUM_FISHQUEEN_H

#include "Fish.h"

/**
 *  Class describing a Queen fish */
class FishQueen : public Fish
{
private:
    /// Keeps track of curent phase for sin function
    double mPhase = 0;

public:
    /// Default constructor (disabled)
    FishQueen() = delete;

    /// Copy constructor (disabled)
    FishQueen(const FishQueen &) = delete;

    /// Assignment operator
    void operator=(const FishQueen &) = delete;

    /**
     * Constructor
     * @param aquarium Aquarium this fish is a member of
     */
    FishQueen(Aquarium *aquarium);

    /**
     * Save this fish to an XML node
     * @param node The parent node we are going to be a child of
     * @return
     */
    wxXmlNode* XmlSave(wxXmlNode* node) override;

    /**
     * Handle updates in time of our fish
     *
     * This is called before we draw and allows us to
     * move our fish. We add our speed times the amount
     * of time that has elapsed.
     * @param elapsed Time elapsed since the class call
     */
    void Update(double elapsed) override;
};


#endif //AQUARIUM_FISHQUEEN_H
