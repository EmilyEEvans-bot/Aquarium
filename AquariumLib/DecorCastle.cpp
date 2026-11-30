/**
 * @file DecorCastle.cpp
 * @author Emily Evans
 */

#include "pch.h"

#include "DecorCastle.h"
#include "Aquarium.h"

#include <string>

using namespace std;

/// Fish filename
const wstring DecorCastleImageName = L"images/castle.png";

DecorCastle::DecorCastle(Aquarium *aquarium) : Item(aquarium,  DecorCastleImageName)
{

}

wxXmlNode* DecorCastle::XmlSave(wxXmlNode* node)
{
    auto itemNode = Item::XmlSave(node);
    itemNode->AddAttribute(L"type", L"castle");

    return itemNode;
}


