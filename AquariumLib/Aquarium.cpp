/**
 * @file Aquarium.cpp
 * @author Emily Evans
 */

#include "pch.h"
#include<memory>

#include <wx/xml/xml.h>

#include "Aquarium.h"

#include "DecorCastle.h"
#include "FishAngel.h"
#include "FishBeta.h"
#include "FishQueen.h"

using namespace std;

/// Initial fish X location
const int InitialX = 200;

/// Initial fish Y location
const int InitialY = 200;

/// Distance other fish traverse when Magnemo is active
const double PullDistance = 100;

void Aquarium::XmlItem(wxXmlNode* node)
{
    shared_ptr<Item> item;

    // We have an item. What type?
    auto type = node->GetAttribute(L"type");
    if (type == L"beta")
    {
        item = make_shared<FishBeta>(this);
    }
    if (type == L"angel")
    {
        item = make_shared<FishAngel>(this);
    }
    if (type == L"queen")
    {
        item = make_shared<FishQueen>(this);
    }
    if (type == L"castle")
    {
        item = make_shared<DecorCastle>(this);
    }

    if (item != nullptr)
    {

        Add(item);
        item->XmlLoad(node);
    }
}

Aquarium::Aquarium()
{
    mBackground = make_unique<wxBitmap>( L"images/background1.png", wxBITMAP_TYPE_ANY);

    // Seed the random number generator
    std::random_device rd;
    mRandom.seed(rd());
}


void Aquarium::OnDraw(wxDC *dc)
{
    wxFont font(wxSize(0, 20),
            wxFONTFAMILY_SWISS,
            wxFONTSTYLE_NORMAL,
            wxFONTWEIGHT_NORMAL);
    dc->SetFont(font);
    dc->SetTextForeground(wxColour(0, 64, 0));
    dc->DrawText(L"Under the Sea!", 10, 10);

    dc->DrawBitmap(*mBackground, 0, 0);

    for (auto item : mItems)
    {
        item->Draw(dc);
    }
}

void Aquarium::Add(std::shared_ptr<Item> item)
{
    item->SetLocation(InitialX, InitialY);
    mItems.push_back(item);
}

std::shared_ptr<Item> Aquarium::HitTest(int x, int y)
{
    for (auto i = mItems.rbegin(); i != mItems.rend();  i++)
    {
        if ((*i)->HitTest(x, y))
        {
            return *i;
        }
    }

    return  nullptr;
}

std::shared_ptr<Item> Aquarium::DCHitTest(int x, int y)
{
    for (auto i = mItems.rbegin(); i != mItems.rend();  i++)
    {
        if ((*i)->DCHitTest(x, y))
        {
            return *i;
        }
    }
    return  nullptr;
}

void Aquarium::MoveToTop(std::shared_ptr<Item> item)
{
    auto loc = find(begin(mItems), end(mItems), item);
    if (loc != end(mItems))
    {
        mItems.erase(loc);
        mItems.push_back(item);
    }
}

void Aquarium::DoubleClick(std::shared_ptr<Item> item)
{
    for(shared_ptr<Item>& i : mItems)
    {
        i->DoubleClick(item, PullDistance);

    }
}

void Aquarium::Save(const wxString& filename)
{
    wxXmlDocument xmlDoc;

    auto root = new wxXmlNode(wxXML_ELEMENT_NODE, L"aqua");
    xmlDoc.SetRoot(root);

    // Iterate over all items and save them
    for (auto item : mItems)
    {
        item->XmlSave(root);
    }

    if(!xmlDoc.Save(filename, wxXML_NO_INDENTATION))
    {
        wxMessageBox(L"Write to XML failed");
        return;
    }
}

void Aquarium::Load(const wxString& filename)
{
    wxXmlDocument xmlDoc;
    if(!xmlDoc.Load(filename))
    {
        wxMessageBox(L"Unable to load Aquarium file");
        return;
    }

    Clear();

    // Get the XML document root node
    auto root = xmlDoc.GetRoot();

    //
    // Traverse the children of the root
    // node of the XML document in memory!!!!
    //
    auto child = root->GetChildren();
    for( ; child; child=child->GetNext())
    {
        auto name = child->GetName();
        if(name == L"item")
        {
            XmlItem(child);
        }
    }
}

void Aquarium::Clear()
{
    mItems.clear();
}

void Aquarium::Update(double elapsed)
{
    for (auto item : mItems)
    {
        item->Update(elapsed);
    }
}

