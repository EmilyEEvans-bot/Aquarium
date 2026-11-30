/**
 * @file FishQueen.cpp
 * @author Emily Evans
 */

#include "pch.h"

#include "FishQueen.h"
#include "Aquarium.h"

#include <string>

using namespace std;

/// Fish filename
const wstring FishQueenImageName = L"images/queen.png";

FishQueen::FishQueen(Aquarium *aquarium) : Fish(aquarium, FishQueenImageName)
{

}

wxXmlNode* FishQueen::XmlSave(wxXmlNode* node)
{
    auto itemNode = Fish::XmlSave(node);
    itemNode->AddAttribute(L"type", L"queen");

    return itemNode;
}

void FishQueen::Update(double elapsed)
{
    double x = GetX() + (GetSpeedX()) * elapsed;
    mPhase += elapsed * GetSpeedX() * 0.2;
    double a = 20;
    double y = GetY() + (GetSpeedY()) * elapsed + a * cos(mPhase);

    SetLocation(x, y);

    SetDirection();
}