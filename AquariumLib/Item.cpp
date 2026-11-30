/**
 * @file Item.cpp
 * @author Emily Evans
 */

#include "pch.h"
#include "Item.h"

using namespace std;

Item::Item(Aquarium *aquarium, const std::wstring &filename) : mAquarium(aquarium)
{
    mItemImage = make_unique<wxImage>(filename, wxBITMAP_TYPE_ANY);
    mItemBitmap = make_unique<wxBitmap>(*mItemImage);
}

void Item::Draw(wxDC *dc)
{
    double wid = mItemBitmap->GetWidth();
    double hit = mItemBitmap->GetHeight();
    dc->DrawBitmap(*mItemBitmap,
            int(GetX() - wid / 2),
            int(GetY() - hit / 2));
}

bool Item::HitTest(int x, int y)
{
    double wid = mItemBitmap->GetWidth();
    double hit = mItemBitmap->GetHeight();

    // Make x and y relative to the top-left corner of the bitmap image
    // Subtracting the center makes x, y relative to the image center
    // Adding half the size makes x, y relative to theimage top corner
    double testX = x - GetX() + wid / 2;
    double testY = y - GetY() + hit / 2;

    // Test to see if x, y are in the image
    if (testX < 0 || testY < 0 || testX >= wid || testY >= hit)
    {
        // We are outside the image
        return false;
    }

    // Test to see if x, y are in the drawn part of the image
    // If the location is transparent, we are not in the drawn
    // part of the image
    return !mItemImage->IsTransparent((int)testX, (int)testY);
}


void Item::DoubleClick(std::shared_ptr<Item> item, double MoveDist)
{
    double xMag = item->GetX();
    double yMag = item->GetY();

    double deltaX = mX - xMag;
    double deltaY = mY - yMag;

    double dist = sqrt((deltaX * deltaX) + (deltaY * deltaY));

    if (dist == 0) { return;}

    if (dist < MoveDist)
    {
        mX = xMag;
        mY = yMag;
        return;
    }

    deltaX *= MoveDist / dist;
    deltaY *= MoveDist / dist;

    mX -= deltaX;
    mY -= deltaY;
}

wxXmlNode* Item::XmlSave(wxXmlNode* node)
{
    auto itemNode = new wxXmlNode(wxXML_ELEMENT_NODE, L"item");
    node->AddChild(itemNode);

    itemNode->AddAttribute(L"x", wxString::FromDouble(mX));
    itemNode->AddAttribute(L"y", wxString::FromDouble(mY));

    return itemNode;
}

void Item::XmlLoad(wxXmlNode* node)
{
    node->GetAttribute(L"x", L"0").ToDouble(&mX);
    node->GetAttribute(L"y", L"0").ToDouble(&mY);
}


void Item::SetMirror(bool m) {
    if(m != mMirror)
    {
        // This code only executes if the mirror state changes
        mMirror = m;
        if (mMirror)
        {
            mItemBitmap = make_unique<wxBitmap>(mItemImage->Mirror());

        }
        else
        {
            mItemBitmap = make_unique<wxBitmap>(*mItemImage);
        }
    }
}
