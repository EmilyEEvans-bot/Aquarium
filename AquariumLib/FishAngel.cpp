/**
 * @file FishAngel.cpp
 * @author Emily Evans
 */

#include "pch.h"

#include "FishAngel.h"
#include "Aquarium.h"

#include <string>

using namespace std;

/// Fish filename
const wstring FishAngelImageName = L"images/angelfish.png";

FishAngel::FishAngel(Aquarium *aquarium) : Fish(aquarium, FishAngelImageName)
{

}

wxXmlNode* FishAngel::XmlSave(wxXmlNode* node)
{
    auto itemNode = Fish::XmlSave(node);
    itemNode->AddAttribute(L"type", L"angel");

    return itemNode;
}

