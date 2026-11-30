/**
 * @file AquariumApp.h
 * @author Emily Evans
 *
 * Main application class
 */

#ifndef AQUARIUM_AQUARIUMAPP_H
#define AQUARIUM_AQUARIUMAPP_H

/**
 * Main application class */
class AquariumApp : public wxApp
{
private:

public:

    /**
     * Initialize the application.
     * @return
     */
    bool OnInit() override;
};


#endif //AQUARIUM_AQUARIUMAPP_H
