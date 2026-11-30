/**
 * @file FishBeta.cpp
 * @author Emily Evans
 */

#include "pch.h"

#include "FishBeta.h"
#include "Aquarium.h"

#include <string>

using namespace std;

/// Fish filename
const wstring FishBetaImageName = L"images/beta.png";

FishBeta::FishBeta(Aquarium *aquarium) : Fish(aquarium,  FishBetaImageName)
{
    SetSpeedY(80);
}

wxXmlNode* FishBeta::XmlSave(wxXmlNode* node)
{
    auto itemNode = Fish::XmlSave(node);
    itemNode->AddAttribute(L"type", L"beta");

    return itemNode;
}

void FishBeta::Update(double elapsed)
{
    double speedX = GetSpeedX();
    double speedY = GetSpeedY();
    
    SetLocation(GetX() + GetSpeedX() * elapsed,
        GetY() + GetSpeedY() * elapsed);

    if (speedX > 0 && GetX() >= GetAquarium()->GetWidth() - 10 - GetWidth()/2)
    {
        SetLocation(GetWidth()/2 - 10, GetY());
    }
    if (speedX < 0 && GetX() <= GetWidth()/2 - 10)
    {
        SetLocation(GetAquarium()->GetWidth() - 10 - GetWidth()/2, GetY());
    }
    if (speedY > 0 && GetY() >= GetAquarium()->GetHeight() - GetHeight()/2)
    {
        speedY = -speedY;
    }
    if (speedY < 0 && GetY() <= GetHeight()/2)
    {
        speedY = -speedY;
    }

    SetSpeedY(speedY);
}

