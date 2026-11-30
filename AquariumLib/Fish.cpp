/**
 * @file Fish.cpp
 * @author emily
 */

#include "pch.h"

#include "Fish.h"

#include <random>

#include "Aquarium.h"

/// Maximum speed in the X direction in
/// in pixels per second
const double MaxSpeedX = 50;

/// Minimum speed in the X direction in
/// pixels per second
const double MinSpeedX = 20;

Fish::Fish(Aquarium *aquarium, const std::wstring &filename) :
    Item(aquarium, filename)
{
    std::uniform_real_distribution<> distribution(MinSpeedX, MaxSpeedX);
    mSpeedX = distribution(aquarium->GetRandom());
    mSpeedY = distribution(aquarium->GetRandom());
}

void Fish::Update(double elapsed)
{
    SetLocation(GetX() + mSpeedX * elapsed,
        GetY() + mSpeedY * elapsed);

    SetDirection();
}

wxXmlNode *Fish::XmlSave(wxXmlNode *node)
{
    auto itemNode = Item::XmlSave(node);
    itemNode->AddAttribute(L"speedx", wxString::FromDouble(mSpeedX));
    itemNode->AddAttribute(L"speedy", wxString::FromDouble(mSpeedY));

    return itemNode;
}

void Fish::SetDirection()
{
    if (mSpeedX > 0 && GetX() >= GetAquarium()->GetWidth() - 10 - GetWidth()/2)
    {
        mSpeedX = -mSpeedX;
        SetMirror(true);
    }
    if (mSpeedX < 0 && GetX() <= GetWidth()/2 - 10)
    {
        mSpeedX = -mSpeedX;
        SetMirror(false);
    }
    if (mSpeedY > 0 && GetY() >= GetAquarium()->GetHeight() - GetHeight()/2)
    {
        mSpeedY = -mSpeedY;
    }
    if (mSpeedY < 0 && GetY() <= GetHeight()/2)
    {
        mSpeedY = -mSpeedY;
    }
}