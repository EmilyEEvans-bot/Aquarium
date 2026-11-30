/**
 * @file FishBeta.h
 * @author Emily Evans
 *
 * Class describing a beta fish
 */

#ifndef AQUARIUM_FISHBETA_H
#define AQUARIUM_FISHBETA_H

#include "Fish.h"

/**
 *  Class describing a Beta fish */
class FishBeta : public Fish
{
private:
    /// Fish is swimming in sine wave
    double mPhase = 0;

public:
    /// Default constructor (disabled)
    FishBeta() = delete;

    /// Copy constructor (disabled)
    FishBeta(const FishBeta &) = delete;

    /// Assignment operator
    void operator=(const FishBeta &) = delete;

    /**
     * Constructor
     * @param aquarium Aquarium this fish is a member of
     */
    FishBeta(Aquarium *aquarium);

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


#endif //AQUARIUM_FISHBETA_H
