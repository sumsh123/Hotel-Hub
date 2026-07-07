#include <wx/wx.h>
#include <wx/spinctrl.h>
#include <string>
#include <cctype>
#include <fstream>
#include <iostream>
using namespace std;

class GoodbyeFrame;
class ReviewFrame;
struct Hotel {
    string name, city;
    string contact;
    int stdP, delP, luxP;
    bool wifi;
    bool breakfast;
    bool pool;
    bool gym;
    bool spa;
    bool bakery;
};
struct GiftItem {
    string name;
    int price;
};
struct Booking {
	double pricePerNight;
    int days;
    int id;
    string guest;
    string city;
    string hotel;
    string type;
    int rooms;
    string inDate, outDate;
    bool wifi, breakfast, pool;
    bool gym;
    bool spa;
    bool bakery;
    double roomPrice;
    double facilityPrice;
    double tax; 
    double total;
};
#define MAX_HOTELS 30
#define MAX_BOOKINGS 20
struct Review {
    string hotel;
    string text;
};
#define MAX_REVIEWS 50
class System {
public:	
	System() {
    hotelCount = 0;
    bookingCount = 0;
    reviewCount = 0;
    giftCount = 0;
}
    Hotel hotels[MAX_HOTELS];
    Booking bookings[MAX_BOOKINGS];
    int hotelCount = 0;
    int bookingCount = 0;
    Review reviews[MAX_REVIEWS];
	int reviewCount=0;	
	GiftItem gifts[200]; int giftCount = 0;
    int nextID = 1000;
    double calc( Booking& b, int base) {
    b.pricePerNight = base;	
	double room = base * b.days;
    double facility = 0;
    if (b.wifi) facility += 1000;
    if (b.breakfast) facility += 2000;
    if (b.pool) facility += 3000;
    if (b.gym) facility += 1500;
    if (b.spa) facility += 2500;
    if (b.bakery) facility += 800;
    double subtotal = room + facility;
    double tax = subtotal * 0.05;
    return subtotal + tax;
}
    Booking* find(int id) {
        for (int i = 0; i < bookingCount; i++)
            if (bookings[i].id == id)
                return &bookings[i];
        return nullptr;
    }
void seed();
void seedGifts();
void saveHotels();
void saveBookings();
void saveReviews();
void loadHotels();
void loadBookings();
void loadReviews();
};
void System::seedGifts() {
    giftCount = 0;   
    gifts[giftCount++] = {"Keychain", 300};
    gifts[giftCount++] = {"Mug", 800};
    gifts[giftCount++] = {"Teddy Bear", 1500};
    gifts[giftCount++] = {"Perfume", 2500};
    gifts[giftCount++] = {"Mini Souvenir Box", 1200};
    gifts[giftCount++] = {"Postcard Set", 200};
    gifts[giftCount++] = {"Fridge Magnet", 350};
    gifts[giftCount++] = {"Pen Set", 400};
    gifts[giftCount++] = {"Notebook", 500};
    gifts[giftCount++] = {"Photo Frame", 900};
    gifts[giftCount++] = {"Chocolate Box", 1200};
    gifts[giftCount++] = {"Candle Set", 1000};
    gifts[giftCount++] = {"Handmade Soap", 700};
    gifts[giftCount++] = {"Mini Backpack", 1800};
    gifts[giftCount++] = {"Travel Pillow", 1600};
    gifts[giftCount++] = {"Wall Art", 2200};
    gifts[giftCount++] = {"Tea Set", 3000};
    gifts[giftCount++] = {"Wallet", 2000};
    gifts[giftCount++] = {"Sunglasses", 3500};
    gifts[giftCount++] = {"Luxury Gift Box", 5000};
}
void System::saveBookings() {
    std::ofstream file("bookings.txt"); 
    file << bookingCount << "\n";
    for (int i = 0; i < bookingCount; i++) {
        Booking &b = bookings[i];
        file << b.id << "\n";
        file << b.guest << "\n";
        file << b.city << "\n";
        file << b.hotel << "\n";
        file << b.type << "\n";
        file << b.rooms << "\n";
         file << b.days << "\n";
         file << b.pricePerNight << "\n";
        file << b.inDate << "\n";
        file << b.outDate << "\n";       
        file << b.wifi << " " << b.breakfast << " " << b.pool << " "
             << b.gym << " " << b.spa << " " << b.bakery << "\n";
        file << b.roomPrice << " " << b.facilityPrice << " "
             << b.tax << " " << b.total << "\n";
    }
    file.close();
}
void System::saveHotels() {
    ofstream file("hotels.txt");
    file << hotelCount << "\n";
    for (int i = 0; i < hotelCount; i++) {
        Hotel &h = hotels[i];
        file << h.name << "\n";
        file << h.city << "\n";
        file << h.contact << "\n";
        file << h.stdP << " " << h.delP << " " << h.luxP << "\n";
        file << h.wifi << " " << h.breakfast << " "
             << h.pool << " " << h.gym << " "
             << h.spa << " " << h.bakery << "\n";
    }
    file.close();
}
void System::loadHotels() {
    ifstream file("hotels.txt");
    if (!file) return;
    file >> hotelCount;
    file.ignore();
    for (int i = 0; i < hotelCount; i++) {
        Hotel &h = hotels[i];
        getline(file, h.name);
        getline(file, h.city);
        getline(file, h.contact);
        file >> h.stdP >> h.delP >> h.luxP;
        file >> h.wifi >> h.breakfast >> h.pool
             >> h.gym >> h.spa >> h.bakery;
        file.ignore();
    }
    file.close();
}
void System::saveReviews() {
    ofstream file("reviews.txt");
    file << reviewCount << "\n";
    for (int i = 0; i < reviewCount; i++) {
        file << reviews[i].hotel << "\n";
        file << reviews[i].text << "\n";
    }
    file.close();
}
void System::loadReviews() {
	if (reviewCount < 0 || reviewCount > MAX_REVIEWS)   
	reviewCount = 0;
for (int i = 0; i < MAX_REVIEWS; i++) {
    reviews[i].hotel = "";
    reviews[i].text = "";
}
    ifstream file("reviews.txt");
    if (!file) {
        reviewCount = 0;
        return;
    }
    file >> reviewCount;
    file.ignore();
    if (reviewCount < 0 || reviewCount > MAX_REVIEWS) {
        reviewCount = 0;
        file.close();
        return;
    }
    for (int i = 0; i < reviewCount; i++) {
        if (!getline(file, reviews[i].hotel)) {
            reviewCount = i;
            break;
        }
        if (!getline(file, reviews[i].text)) {
            reviewCount = i;
            break;
        }
    }
    file.close();
}
void System::loadBookings() {
	for (int i = 0; i < MAX_REVIEWS; i++) {
        reviews[i].hotel = "";
        reviews[i].text = "";
    }
    ifstream file("bookings.txt");
    if (!file) return;

    file >> bookingCount;
    file.ignore();
    for (int i = 0; i < bookingCount; i++) {
        Booking &b = bookings[i];
        file >> b.id;
        file.ignore();
        getline(file, b.guest);
        getline(file, b.city);
        getline(file, b.hotel);
        getline(file, b.type);
        file >> b.rooms;     
file.ignore();
 file >> b.days;
        file.ignore();      
        file >> b.pricePerNight;
file.ignore();
        getline(file, b.inDate);
        getline(file, b.outDate);
        file >> b.wifi >> b.breakfast >> b.pool
             >> b.gym >> b.spa >> b.bakery;
        file >> b.roomPrice >> b.facilityPrice >> b.tax >> b.total;
        file.ignore();
    }
    file.close();
}
   void System:: seed() {
if (hotelCount > 0) return;
    Hotel h;
    h.name = "Pearl Continental";
    h.city = "Karachi";
    h.contact = "03001234567";
    h.stdP = 12000; h.delP = 15000; h.luxP = 20000;
    h.wifi = true; h.breakfast = true; h.pool = true;
    h.gym = true; h.spa = true; h.bakery = false;
    hotels[hotelCount++] = h;

    h.name = "Movenpick";
    h.city = "Karachi";
    h.contact = "03011234567";
    h.stdP = 14000; h.delP = 18000; h.luxP = 25000;
    h.wifi = true; h.breakfast = true; h.pool = true;
    h.gym = true; h.spa = false; h.bakery = true;
    hotels[hotelCount++] = h;

    h.name = "Avari Tower";
    h.city = "Karachi";
    h.contact = "03021234567";
    h.stdP = 11000; h.delP = 14000; h.luxP = 19000;
    h.wifi = true; h.breakfast = true; h.pool = false;
    h.gym = false; h.spa = false; h.bakery = true;
    hotels[hotelCount++] = h;

    h.name = "Serena";
    h.city = "Islamabad";
    h.contact = "03111234567";
    h.stdP = 18000; h.delP = 22000; h.luxP = 30000;
    h.wifi = true; h.breakfast = true; h.pool = false;
    h.gym = true; h.spa = true; h.bakery = false;
    hotels[hotelCount++] = h;

    h.name = "Marriott";
    h.city = "Islamabad";
    h.contact = "03121234567";
    h.stdP = 16000; h.delP = 21000; h.luxP = 28000;
    h.wifi = true; h.breakfast = true; h.pool = true;
    h.gym = true; h.spa = false; h.bakery = true;
    hotels[hotelCount++] = h;

    h.name = "Envoy Continental";
    h.city = "Islamabad";
    h.contact = "03131234567";
    h.stdP = 10000; h.delP = 13000; h.luxP = 17000;
    h.wifi = true; h.breakfast = false; h.pool = false;
    h.gym = false; h.spa = false; h.bakery = false;
    hotels[hotelCount++] = h;

    h.name = "Avari Lahore";
    h.city = "Lahore";
    h.contact = "03221234567";
    h.stdP = 9000; h.delP = 12000; h.luxP = 16000;
    h.wifi = true; h.breakfast = false; h.pool = true;
    h.gym = true; h.spa = false; h.bakery = true;
    hotels[hotelCount++] = h;

    h.name = "Pearl Continental Lahore";
    h.city = "Lahore";
    h.contact = "03231234567";
    h.stdP = 13000; h.delP = 17000; h.luxP = 23000;
    h.wifi = true; h.breakfast = true; h.pool = true;
    h.gym = true; h.spa = true; h.bakery = false;
    hotels[hotelCount++] = h;

    h.name = "Faletti's Hotel";
    h.city = "Lahore";
    h.contact = "03241234567";
    h.stdP = 8000; h.delP = 11000; h.luxP = 15000;
    h.wifi = true; h.breakfast = true; h.pool = false;
    h.gym = false; h.spa = false; h.bakery = true;
    hotels[hotelCount++] = h;
    string defaultReviews[10][5] = {
    {"Excellent service!", "Very clean rooms", "Loved the food", "Friendly staff", "Great experience"},
    {"Luxury stay!", "Amazing view", "Comfortable beds", "Perfect location", "Worth the price"},
    {"Good hotel", "Nice environment", "Clean and quiet", "Breakfast was good", "Satisfied stay"}
};
}

System sys;

class MenuFrame;
class BookFrame;
class AddHotelFrame;
class GiftShopFrame;

class WelcomeFrame : public wxFrame {
public:
WelcomeFrame() : wxFrame(nullptr, wxID_ANY, "Hotel Hub", wxDefaultPosition, wxSize(520,500)) {

    wxPanel* p = new wxPanel(this);
    p->SetBackgroundColour(wxColour("#0f172a"));

    wxBoxSizer* mainSizer = new wxBoxSizer(wxVERTICAL);
    mainSizer->AddStretchSpacer(1);

    wxPanel* topLine = new wxPanel(p, wxID_ANY, wxDefaultPosition, wxSize(520,4));
    topLine->SetBackgroundColour(wxColour("#2ec4b6"));
    mainSizer->Add(topLine, 0, wxEXPAND);

    mainSizer->AddSpacer(40);

    wxStaticText* title = new wxStaticText(p, wxID_ANY, "HOTEL HUB",
        wxDefaultPosition, wxDefaultSize, wxALIGN_CENTER);
    title->SetForegroundColour(wxColour("#ffffff"));
    title->SetFont(wxFont(28, wxFONTFAMILY_SWISS,
                          wxFONTSTYLE_NORMAL,
                          wxFONTWEIGHT_BOLD));
    mainSizer->Add(title, 0, wxALIGN_CENTER | wxBOTTOM, 8);
    
    wxStaticText* sub = new wxStaticText(p, wxID_ANY,
        "Luxury stays made simple",
        wxDefaultPosition, wxDefaultSize, wxALIGN_CENTER);
    sub->SetForegroundColour(wxColour("#2ec4b6"));
    sub->SetFont(wxFont(12, wxFONTFAMILY_SWISS,
                        wxFONTSTYLE_ITALIC,
                        wxFONTWEIGHT_NORMAL));
    mainSizer->Add(sub, 0, wxALIGN_CENTER | wxBOTTOM, 20);
  
    wxPanel* line = new wxPanel(p, wxID_ANY,
        wxDefaultPosition, wxSize(260,2));
    line->SetBackgroundColour(wxColour("#2ec4b6"));
    mainSizer->Add(line, 0, wxALIGN_CENTER | wxBOTTOM, 30);


    wxBoxSizer* cardRow = new wxBoxSizer(wxHORIZONTAL);

    auto makeCard = [&](string num, string label) {
        wxPanel* card = new wxPanel(p, wxID_ANY,
            wxDefaultPosition, wxSize(110,70));
        card->SetBackgroundColour(wxColour("#1e293b"));

        wxBoxSizer* cs = new wxBoxSizer(wxVERTICAL);

        wxStaticText* n = new wxStaticText(card, wxID_ANY, num,
            wxDefaultPosition, wxDefaultSize, wxALIGN_CENTER);
        n->SetForegroundColour(wxColour("#2ec4b6"));
        n->SetFont(wxFont(16, wxFONTFAMILY_SWISS,
                          wxFONTSTYLE_NORMAL,
                          wxFONTWEIGHT_BOLD));

        wxStaticText* l = new wxStaticText(card, wxID_ANY, label,
            wxDefaultPosition, wxDefaultSize, wxALIGN_CENTER);
        l->SetForegroundColour(wxColour("#94a3b8"));
        l->SetFont(wxFont(8, wxFONTFAMILY_SWISS,
                          wxFONTSTYLE_NORMAL,
                          wxFONTWEIGHT_NORMAL));

        cs->AddStretchSpacer(1);
        cs->Add(n, 0, wxALIGN_CENTER);
        cs->Add(l, 0, wxALIGN_CENTER);
        cs->AddStretchSpacer(1);
        card->SetSizer(cs);

        return card;
    };

    cardRow->AddStretchSpacer(1);
    cardRow->Add(makeCard("9+", "Hotels"), 0, wxALL, 8);
    cardRow->Add(makeCard("3", "Cities"), 0, wxALL, 8);
    cardRow->Add(makeCard("24/7", "Support"), 0, wxALL, 8);
    cardRow->AddStretchSpacer(1);

    mainSizer->Add(cardRow, 0, wxEXPAND | wxLEFT | wxRIGHT, 20);
    mainSizer->AddSpacer(30);


    wxButton* btn = new wxButton(p, wxID_ANY, "ENTER SYSTEM",
        wxDefaultPosition, wxSize(220,50));
    btn->SetBackgroundColour(wxColour("#2ec4b6"));
    btn->SetForegroundColour(*wxWHITE);
    btn->SetFont(wxFont(11, wxFONTFAMILY_SWISS,
                        wxFONTSTYLE_NORMAL,
                        wxFONTWEIGHT_BOLD));
    mainSizer->Add(btn, 0, wxALIGN_CENTER | wxBOTTOM, 20);


    wxStaticText* footer = new wxStaticText(p, wxID_ANY,
        "2025 Hotel Hub  |  All Rights Reserved",
        wxDefaultPosition, wxDefaultSize, wxALIGN_CENTER);
    footer->SetForegroundColour(wxColour("#334155"));
    footer->SetFont(wxFont(8, wxFONTFAMILY_SWISS,
                           wxFONTSTYLE_NORMAL,
                           wxFONTWEIGHT_NORMAL));
    mainSizer->Add(footer, 0, wxALIGN_CENTER | wxBOTTOM, 15);


    wxPanel* botLine = new wxPanel(p, wxID_ANY,
        wxDefaultPosition, wxSize(520,4));
    botLine->SetBackgroundColour(wxColour("#2ec4b6"));
    mainSizer->Add(botLine, 0, wxEXPAND);

    mainSizer->AddStretchSpacer(1);
    p->SetSizer(mainSizer);

    btn->Bind(wxEVT_BUTTON, &WelcomeFrame::goMenu, this);
}

    void goMenu(wxCommandEvent&);
};

class GiftShopFrame : public wxFrame {
public:
    wxPanel* p;
    wxScrolledWindow* scroller;
    wxBoxSizer* sizer;
    wxCheckBox* boxes[200];

    wxTextCtrl* search;

    GiftShopFrame()
    : wxFrame(nullptr, wxID_ANY, "Gift Shop",
              wxDefaultPosition, wxSize(650, 650)) {

        p = new wxPanel(this);
        p->SetBackgroundColour(wxColour("#0f172a"));

        search = new wxTextCtrl(p, wxID_ANY, "",
                               wxPoint(20, 20), wxSize(250, 25));

        wxButton* btn = new wxButton(p, wxID_ANY,
                                     "Search",
                                     wxPoint(280, 20));

        wxButton* checkout = new wxButton(p, wxID_ANY,
                                          "Checkout",
                                          wxPoint(380, 20),
                                          wxSize(120, 30));

        scroller = new wxScrolledWindow(p, wxID_ANY,
                                       wxPoint(20, 60),
                                       wxSize(580, 500));

        scroller->SetScrollRate(5, 5);
        scroller->SetBackgroundColour(wxColour("#0f172a"));

        sizer = new wxBoxSizer(wxVERTICAL);
        scroller->SetSizer(sizer);

        CallAfter([&]() {
            loadAll();
        });

        btn->Bind(wxEVT_BUTTON, [&](wxCommandEvent&) {

            string key = search->GetValue().ToStdString();

            sizer->Clear(true);

            for (int i = 0; i < sys.giftCount; i++) {

                string name = sys.gifts[i].name;

                if (name.find(key) != string::npos) {

                    wxString item;
                    item << name << " - Rs "
                         << sys.gifts[i].price;

                    boxes[i] = new wxCheckBox(scroller,
                                               wxID_ANY,
                                               item);

                    sizer->Add(boxes[i], 0, wxALL, 5);
                }
            }

            scroller->FitInside();
        });

        checkout->Bind(wxEVT_BUTTON, [&](wxCommandEvent&) {

            int total = 0;
            bool found = false;

            for (int i = 0; i < sys.giftCount; i++) {

                if (boxes[i] && boxes[i]->IsChecked()) {
                    total += sys.gifts[i].price;
                    found = true;
                }
            }

            if (!found) {
                wxMessageBox("No items selected!");
                return;
            }

            wxString msg;
            msg << "TOTAL BILL: Rs " << total;

            wxMessageBox(msg, "Checkout");
        });
        scroller->SetBackgroundColour(wxColour("#0f172a"));
    }

    void loadAll() {

    sizer->Clear(true);

    for (int i = 0; i < sys.giftCount; i++) {

        wxPanel* card = new wxPanel(scroller, wxID_ANY);
        card->SetBackgroundColour(wxColour("#1e293b")); 

        wxBoxSizer* cardSizer = new wxBoxSizer(wxHORIZONTAL);

        wxCheckBox* cb = new wxCheckBox(
            card,
            wxID_ANY,
            sys.gifts[i].name + " - Rs " + to_string(sys.gifts[i].price)
        );

        cb->SetForegroundColour(*wxWHITE);
        cb->SetFont(wxFont(10, wxFONTFAMILY_SWISS,
                           wxFONTSTYLE_NORMAL,
                           wxFONTWEIGHT_BOLD));

        boxes[i] = cb;

        cardSizer->Add(cb, 0, wxALL, 8);

        card->SetSizer(cardSizer);

        sizer->Add(card, 0, wxEXPAND | wxALL, 5);
    }

    scroller->FitInside();
    scroller->Layout();
}
};

class AddHotelFrame : public wxFrame {
public:
    AddHotelFrame() : wxFrame(nullptr, wxID_ANY, "ADD HOTEL", wxDefaultPosition, wxSize(400,400)) {

        wxPanel* p = new wxPanel(this);
        p->SetBackgroundColour(wxColour("#1e1e2f"));

        auto L = [&](string t, int x, int y){
            wxStaticText* s = new wxStaticText(p, wxID_ANY, t, wxPoint(x,y));
            s->SetForegroundColour(*wxWHITE);
        };

        L("Hotel Name:",20,30);
        L("City:",20,70);
        L("Std Price:",20,110);
        L("Deluxe Price:",20,150);
        L("Luxury Price:",20,190);

        wxTextCtrl* name = new wxTextCtrl(p, wxID_ANY, "", wxPoint(150,30));
        wxTextCtrl* city = new wxTextCtrl(p, wxID_ANY, "", wxPoint(150,70));

       wxSpinCtrl* s = new wxSpinCtrl(p, wxID_ANY, "", wxPoint(150,110),
                                wxDefaultSize, wxSP_ARROW_KEYS, 0, 1000000);

wxSpinCtrl* d = new wxSpinCtrl(p, wxID_ANY, "", wxPoint(150,150),
                                wxDefaultSize, wxSP_ARROW_KEYS, 0, 1000000);

wxSpinCtrl* l = new wxSpinCtrl(p, wxID_ANY, "", wxPoint(150,190),
                                wxDefaultSize, wxSP_ARROW_KEYS, 0, 1000000);

        wxButton* save = new wxButton(p, wxID_ANY, "SAVE", wxPoint(150,260));

        save->Bind(wxEVT_BUTTON, [=](wxCommandEvent&) {
           Hotel h;

h.name = name->GetValue().ToStdString();
h.city = city->GetValue().ToStdString();
h.contact = "N/A";   

h.stdP = s->GetValue();
h.delP = d->GetValue();
h.luxP = l->GetValue();

h.wifi = false;
h.breakfast = false;
h.pool = false;

sys.hotels[sys.hotelCount++] = h;
sys.saveHotels();
            wxMessageBox("Hotel Added");
        });

        wxButton* back = new wxButton(p, wxID_ANY, "BACK", wxPoint(250,260));
        back->Bind(wxEVT_BUTTON, [&](wxCommandEvent&){ Close(); });
    }
};

class GoodbyeFrame : public wxFrame {
public:
    GoodbyeFrame(wxString msg)
        : wxFrame(nullptr, wxID_ANY, "Goodbye",
                  wxDefaultPosition, wxSize(400,300)) {

        wxPanel* p = new wxPanel(this);
        p->SetBackgroundColour(wxColour("#111827"));

        wxString finalMsg =
            msg + "\n\n"
            "We appreciate your trust in Hotel Hub.\n"
            "Your comfort is our priority.\n"
            "Safe travels";

        wxStaticText* t = new wxStaticText(
            p, wxID_ANY, finalMsg,
            wxPoint(30,50), wxSize(320,120), wxALIGN_CENTER);

        t->SetForegroundColour(*wxWHITE);
        t->Wrap(300);

        wxButton* exitBtn = new wxButton(p, wxID_ANY,
            "Exit", wxPoint(140,200));

        exitBtn->Bind(wxEVT_BUTTON, [&](wxCommandEvent&) {
            Close();
        });
    }
};

class ReviewMenuFrame : public wxFrame {
public:
    ReviewMenuFrame()
        : wxFrame(nullptr, wxID_ANY, "Reviews Menu",
                  wxDefaultPosition, wxSize(350,250)) {    

        wxPanel* p = new wxPanel(this);
        p->SetBackgroundColour(wxColour("#1e1e2f"));

        wxStaticText* title = new wxStaticText(
            p, wxID_ANY, "Choose Option",
            wxPoint(110,30));
        title->SetForegroundColour(wxColour("#2ec4b6"));

        wxButton* addBtn = new wxButton(
            p, wxID_ANY, "Add Review",
            wxPoint(100,80), wxSize(150,40));

        wxButton* viewBtn = new wxButton(
            p, wxID_ANY, "See Reviews",
            wxPoint(100,140), wxSize(150,40));

        addBtn->Bind(wxEVT_BUTTON, [&](wxCommandEvent&) {

            wxFrame* f = new wxFrame(this, wxID_ANY,
                                     "Add Review",
                                     wxDefaultPosition, wxSize(400,350));

            wxPanel* p2 = new wxPanel(f);
            p2->SetBackgroundColour(wxColour("#1e1e2f"));

            wxChoice* hotelChoice = new wxChoice(
                p2, wxID_ANY, wxPoint(20,20), wxSize(340,30));

            hotelChoice->Append("Select Hotel");

            for (int i = 0; i < sys.hotelCount; i++) {
                hotelChoice->Append(sys.hotels[i].name);
            }

            hotelChoice->SetSelection(0);

            wxTextCtrl* input = new wxTextCtrl(
                p2, wxID_ANY, "",
                wxPoint(20,70), wxSize(340,120),
                wxTE_MULTILINE);

            wxButton* submit = new wxButton(
                p2, wxID_ANY, "Submit",
                wxPoint(150,220));

            submit->Bind(wxEVT_BUTTON, [=](wxCommandEvent&) {


wxString sel = hotelChoice->GetStringSelection();

string hotel = sel.ToStdString();
                if (hotel == "Select Hotel") {
                    wxMessageBox("Please select a hotel!");
                    return;
                }

                if (input->GetValue().IsEmpty()) {
                    wxMessageBox("Write a review!");
                    return;
                }

                if (sys.reviewCount >= MAX_REVIEWS) {
    wxMessageBox("Review storage full!");
    return;
}

sys.reviews[sys.reviewCount++] =
    {hotel, input->GetValue().ToStdString()};

                sys.saveReviews();

                wxMessageBox("Review added for " + hotel);
                f->Close();
            });

            f->Show();
        });

        viewBtn->Bind(wxEVT_BUTTON, [&](wxCommandEvent&) {

            wxFrame* f = new wxFrame(this, wxID_ANY,
                                     "See Reviews",
                                     wxDefaultPosition, wxSize(400,350));

            wxPanel* p2 = new wxPanel(f);
            p2->SetBackgroundColour(wxColour("#1e1e2f"));

            wxChoice* hotelChoice = new wxChoice(
                p2, wxID_ANY, wxPoint(20,20), wxSize(340,30));

            hotelChoice->Append("Select Hotel");

            for (int i = 0; i < sys.hotelCount; i++) {
                hotelChoice->Append(sys.hotels[i].name);
            }

            hotelChoice->SetSelection(0);

            wxListBox* list = new wxListBox(
                p2, wxID_ANY,
                wxPoint(20,70), wxSize(340,200));
auto load = [=](){

    list->Clear();

    wxString sel = hotelChoice->GetStringSelection();

    if (sel.IsEmpty() || sel == "Select Hotel") {
        list->Append("Please select a hotel");
        return;
    }

    string hotel = sel.ToStdString();

    bool found = false;

    int safeCount = sys.reviewCount;

    if (safeCount < 0) safeCount = 0;
    if (safeCount > MAX_REVIEWS) safeCount = MAX_REVIEWS;

    for (int i = 0; i < safeCount; i++) {
  if (i >= MAX_REVIEWS) break;
  
        if (sys.reviews[i].hotel.empty())
            continue;

        if (sys.reviews[i].hotel == hotel) {
            list->Append(sys.reviews[i].text);
            found = true;
        }
    }

    if (!found) {
        list->Append("No reviews for this hotel");
    }
};

            load();

            hotelChoice->Bind(wxEVT_CHOICE, [=](wxCommandEvent&) {
                load();
            });

            f->Show();
        });
    }
};
                	
 class MenuFrame : public wxFrame {
public:
	
	void styleHover(wxButton* btn) {

    btn->Bind(wxEVT_ENTER_WINDOW, [=](wxMouseEvent&) {
        btn->SetBackgroundColour(wxColour("#2ec4b6"));
        btn->SetForegroundColour(wxColour("#0f172a"));
        btn->Refresh();
    });

    btn->Bind(wxEVT_LEAVE_WINDOW, [=](wxMouseEvent&) {
        btn->SetBackgroundColour(wxColour("#1e293b"));
        btn->SetForegroundColour(*wxWHITE);
        btn->Refresh();
    });
}

    MenuFrame()
        : wxFrame(nullptr, wxID_ANY, "MENU", wxDefaultPosition, wxSize(400,500)) {

        wxPanel* p = new wxPanel(this);
        p->SetBackgroundColour(wxColour("#0f172a"));

        wxBoxSizer* mainSizer = new wxBoxSizer(wxVERTICAL);
        mainSizer->AddStretchSpacer(1);

        wxStaticText* title = new wxStaticText(p, wxID_ANY, "HOTEL HUB DASHBOARD");
        title->SetForegroundColour(wxColour("#2ec4b6"));
        title->SetFont(wxFont(16, wxFONTFAMILY_SWISS,
                              wxFONTSTYLE_NORMAL,
                              wxFONTWEIGHT_BOLD));

        mainSizer->Add(title, 0, wxALIGN_CENTER | wxTOP | wxBOTTOM, 20);

auto createBtn = [&](string text) {
    wxButton* btn = new wxButton(p, wxID_ANY, text,
                                 wxDefaultPosition, wxSize(300,50));

    btn->SetBackgroundColour(wxColour("#1e293b"));
    btn->SetForegroundColour(wxColour("#f8fafc"));

    btn->SetFont(wxFont(10, wxFONTFAMILY_SWISS,
                        wxFONTSTYLE_NORMAL,
                        wxFONTWEIGHT_BOLD));

    btn->SetWindowStyle(wxBORDER_NONE);

    return btn;
};

        wxButton* add     = createBtn("Add Hotel");
        wxButton* book    = createBtn("Book Hotel");
        wxButton* search  = createBtn("Search Booking");
        wxButton* review  = createBtn("Reviews");
        wxButton* gift    = createBtn("Gift Shop");
        wxButton* compare = createBtn("Compare Hotels");

compare->SetBackgroundColour(wxColour("#1e293b"));
compare->SetForegroundColour(*wxWHITE);
compare->SetFont(wxFont(10, wxFONTFAMILY_SWISS,
                        wxFONTSTYLE_NORMAL,
                        wxFONTWEIGHT_BOLD));

        wxBoxSizer* row1 = new wxBoxSizer(wxHORIZONTAL);
        row1->Add(add, 1, wxEXPAND | wxALL, 5);
        row1->Add(book, 1, wxEXPAND | wxALL, 5);
        mainSizer->Add(row1, 0, wxEXPAND | wxLEFT | wxRIGHT, 20);

        wxBoxSizer* row2 = new wxBoxSizer(wxHORIZONTAL);
        row2->Add(search, 1, wxEXPAND | wxALL, 5);
        row2->Add(review, 1, wxEXPAND | wxALL, 5);
        mainSizer->Add(row2, 0, wxEXPAND | wxLEFT | wxRIGHT, 20);

        wxBoxSizer* row3 = new wxBoxSizer(wxHORIZONTAL);

row3->Add(gift, 1, wxEXPAND | wxALL, 5);
row3->Add(compare, 1, wxEXPAND | wxALL, 5);

mainSizer->Add(row3, 0, wxEXPAND | wxLEFT | wxRIGHT, 20);

        wxStaticText* sub = new wxStaticText(p, wxID_ANY, "Manage Booking");
        sub->SetForegroundColour(wxColour("#94a3b8"));
        mainSizer->Add(sub, 0, wxALIGN_CENTER | wxTOP | wxBOTTOM, 15);

        wxButton* upgrade = createBtn("Upgrade Room");
        wxButton* extend  = createBtn("Extend Stay");
        wxButton* cancel  = createBtn("Cancel Booking");

        wxBoxSizer* row4 = new wxBoxSizer(wxHORIZONTAL);
        row4->Add(upgrade, 1, wxEXPAND | wxALL, 5);
        row4->Add(extend, 1, wxEXPAND | wxALL, 5);
        row4->Add(cancel, 1, wxEXPAND | wxALL, 5);

        mainSizer->Add(row4, 0, wxEXPAND | wxLEFT | wxRIGHT, 20);

        wxButton* back = new wxButton(p, wxID_ANY, "Back",
                                      wxDefaultPosition, wxSize(200,40));
        back->SetBackgroundColour(wxColour("#ef4444"));
        back->SetForegroundColour(*wxWHITE);

        mainSizer->Add(back, 0, wxALIGN_CENTER | wxALL, 20);
        mainSizer->AddStretchSpacer(1);

        p->SetSizer(mainSizer);

styleHover(add);
styleHover(book);
styleHover(search);
styleHover(review);
styleHover(gift);
styleHover(compare);

        add->Bind(wxEVT_BUTTON, &MenuFrame::openAdd, this);
        book->Bind(wxEVT_BUTTON, &MenuFrame::openBook, this);
        back->Bind(wxEVT_BUTTON, &MenuFrame::goBack, this);

        review->Bind(wxEVT_BUTTON, [&](wxCommandEvent&) {
            (new ReviewMenuFrame())->Show();
        });

        search->Bind(wxEVT_BUTTON, [&](wxCommandEvent&) {
            wxTextEntryDialog d(this, "Enter ID:");
            if (d.ShowModal() == wxID_OK) {
                int id = wxAtoi(d.GetValue());
                Booking* b = sys.find(id);

                if (!b) wxMessageBox("Not Found");
                else {
                    wxString s;
                    s << "Guest: " << b->guest
                      << "\nHotel: " << b->hotel
                      << "\nTotal: " << b->total;
                    wxMessageBox(s);
                }
            }
        });

        gift->Bind(wxEVT_BUTTON, [&](wxCommandEvent&) {
            (new GiftShopFrame())->Show();
        });
        
        compare->Bind(wxEVT_BUTTON, [&](wxCommandEvent&) {

    wxFrame* f = new wxFrame(this, wxID_ANY,
                             "Compare Hotels",
                             wxDefaultPosition, wxSize(450,350));

    wxPanel* p = new wxPanel(f);
    p->SetBackgroundColour(wxColour("#1e1e2f"));

    wxStaticText* title = new wxStaticText(p, wxID_ANY,
        "HOTEL PRICE COMPARISON",
        wxPoint(120,15));
    title->SetForegroundColour(wxColour("#2ec4b6"));

    wxStaticText* aLabel = new wxStaticText(p, wxID_ANY,
        "Hotel A:", wxPoint(30,60));
    aLabel->SetForegroundColour(*wxWHITE);

    wxChoice* hotelA = new wxChoice(p, wxID_ANY,
        wxPoint(100,55), wxSize(280,25));

    wxStaticText* bLabel = new wxStaticText(p, wxID_ANY,
        "Hotel B:", wxPoint(30,110));
    bLabel->SetForegroundColour(*wxWHITE);

    wxChoice* hotelB = new wxChoice(p, wxID_ANY,
        wxPoint(100,105), wxSize(280,25));

    for (int i = 0; i < sys.hotelCount; i++) {
        hotelA->Append(sys.hotels[i].name);
        hotelB->Append(sys.hotels[i].name);
    }

    wxStaticText* tLabel = new wxStaticText(p, wxID_ANY,
        "Tier:", wxPoint(30,160));
    tLabel->SetForegroundColour(*wxWHITE);

    wxChoice* tier = new wxChoice(p, wxID_ANY,
        wxPoint(100,155), wxSize(280,25));

    tier->Append("Standard");
    tier->Append("Deluxe");
    tier->Append("Luxury");

    wxStaticText* result = new wxStaticText(p, wxID_ANY,
        "", wxPoint(30,210), wxSize(380,80));
    result->SetForegroundColour(wxColour("#2ec4b6"));

    wxButton* go = new wxButton(p, wxID_ANY,
        "Compare", wxPoint(170,300));

    go->Bind(wxEVT_BUTTON, [=](wxCommandEvent&) {

        string h1 = hotelA->GetStringSelection().ToStdString();
        string h2 = hotelB->GetStringSelection().ToStdString();
        string t  = tier->GetStringSelection().ToStdString();

        if (h1 == "" || h2 == "" || t == "") {
            result->SetLabel("Please select all fields!");
            return;
        }

        if (h1 == h2) {
            result->SetLabel("Please select two different hotels!");
            return;
        }

        int p1 = 0, p2 = 0;

        for (int i = 0; i < sys.hotelCount; i++) {

            if (sys.hotels[i].name == h1) {
                if (t == "Standard") p1 = sys.hotels[i].stdP;
                else if (t == "Deluxe") p1 = sys.hotels[i].delP;
                else p1 = sys.hotels[i].luxP;
            }

            if (sys.hotels[i].name == h2) {
                if (t == "Standard") p2 = sys.hotels[i].stdP;
                else if (t == "Deluxe") p2 = sys.hotels[i].delP;
                else p2 = sys.hotels[i].luxP;
            }
        }

        wxString msg;
        msg << h1 << " ("<<t<<"): Rs " << p1 << "\n";
        msg << h2 << " ("<<t<<"): Rs " << p2 << "\n\n";

        if (p1 < p2)
            msg << h1 << " is cheaper by Rs " << (p2 - p1);
        else if (p2 < p1)
            msg << h2 << " is cheaper by Rs " << (p1 - p2);
        else
            msg << "Both hotels cost the same";

        result->SetLabel(msg);
    });

    f->Show();
});

        cancel->Bind(wxEVT_BUTTON, [&](wxCommandEvent&) {
            wxTextEntryDialog d(this, "Enter ID:");
            if (d.ShowModal() == wxID_OK) {
                int id = wxAtoi(d.GetValue());

                for (int i = 0; i < sys.bookingCount; i++) {
                    if (sys.bookings[i].id == id) {
                        for (int j = i; j < sys.bookingCount - 1; j++)
                            sys.bookings[j] = sys.bookings[j + 1];

                        sys.bookingCount--;
                        sys.saveBookings();
                        wxMessageBox("Cancelled");
                        return;
                    }
                }
                wxMessageBox("Not Found");
            }
        });

        upgrade->Bind(wxEVT_BUTTON, [&](wxCommandEvent&) {

    wxTextEntryDialog idDialog(this, "Enter Booking ID:");
    if (idDialog.ShowModal() != wxID_OK) return;

    int id = wxAtoi(idDialog.GetValue());
    Booking* b = sys.find(id);

    if (!b) {
        wxMessageBox("Booking Not Found!");
        return;
    }

    wxFrame* f = new wxFrame(this, wxID_ANY, "Upgrade Room",
                             wxDefaultPosition, wxSize(420,320));

    wxPanel* p2 = new wxPanel(f);
    p2->SetBackgroundColour(wxColour("#1e1e2f"));

    wxStaticText* title = new wxStaticText(p2, wxID_ANY,
        "ROOM UPGRADE SYSTEM", wxPoint(120,15));
    title->SetForegroundColour(wxColour("#2ec4b6"));

    wxStaticText* fromLabel = new wxStaticText(p2, wxID_ANY,
        "From:", wxPoint(30,60));
    fromLabel->SetForegroundColour(*wxWHITE);

    wxChoice* from = new wxChoice(p2, wxID_ANY, wxPoint(100,55));
    from->Append("Standard");
    from->Append("Deluxe");
    from->Append("Luxury");
    from->SetStringSelection(b->type);

    wxStaticText* toLabel = new wxStaticText(p2, wxID_ANY,
        "To:", wxPoint(30,110));
    toLabel->SetForegroundColour(*wxWHITE);

    wxChoice* to = new wxChoice(p2, wxID_ANY, wxPoint(100,105));
    to->Append("Standard");
    to->Append("Deluxe");
    to->Append("Luxury");

    wxStaticText* info = new wxStaticText(p2, wxID_ANY,
        "", wxPoint(30,160), wxSize(350,60));
    info->SetForegroundColour(wxColour("#2ec4b6"));

    wxButton* check = new wxButton(p2, wxID_ANY,
        "Check Availability", wxPoint(40,240));

    wxButton* confirm = new wxButton(p2, wxID_ANY,
        "Confirm Upgrade", wxPoint(200,240));

    check->Bind(wxEVT_BUTTON, [=](wxCommandEvent&) {

        string fromTier = from->GetStringSelection().ToStdString();
        string toTier   = to->GetStringSelection().ToStdString();

        if (fromTier == toTier) {
            info->SetLabel("Select different tiers");
            return;
        }

        int price = 0;

        if (fromTier == "Standard" && toTier == "Deluxe")
            price = 2000;
        else if (fromTier == "Deluxe" && toTier == "Luxury")
            price = 3000;
        else if (fromTier == "Standard" && toTier == "Luxury")
            price = 5000;
        else {
            info->SetLabel("Invalid upgrade path");
            return;
        }

        wxString msg;
        msg << "Upgrade Available\nPrice: Rs " << price;
        info->SetLabel(msg);
    });

    confirm->Bind(wxEVT_BUTTON, [=](wxCommandEvent&) {

        string fromTier = from->GetStringSelection().ToStdString();
        string toTier   = to->GetStringSelection().ToStdString();

        int price = 0;

        if (fromTier == "Standard" && toTier == "Deluxe")
            price = 2000;
        else if (fromTier == "Deluxe" && toTier == "Luxury")
            price = 3000;
        else if (fromTier == "Standard" && toTier == "Luxury")
            price = 5000;
        else {
            wxMessageBox("Invalid upgrade path!");
            return;
        }

        b->type = toTier;
        b->total += price;

        sys.saveBookings();

        wxMessageBox("Upgrade Successful!\nBill updated.");

        f->Close();
    });

    f->Show();
});

        extend->Bind(wxEVT_BUTTON, [&](wxCommandEvent&) {

    wxTextEntryDialog idDialog(this, "Enter Booking ID:");
    if (idDialog.ShowModal() != wxID_OK) return;

    int id = wxAtoi(idDialog.GetValue());
    Booking* b = sys.find(id);

    if (!b) {
        wxMessageBox("Booking not found!");
        return;
    }

    wxTextEntryDialog nightDialog(this, "Enter extra nights:");
    if (nightDialog.ShowModal() != wxID_OK) return;

    int extra = wxAtoi(nightDialog.GetValue());

    if (extra <= 0) {
        wxMessageBox("Invalid number of nights!");
        return;
    }

    wxFrame* f = new wxFrame(this, wxID_ANY, "Extend Stay",
                             wxDefaultPosition, wxSize(420,300));

    wxPanel* p2 = new wxPanel(f);
    p2->SetBackgroundColour(wxColour("#1e1e2f"));

    wxStaticText* title = new wxStaticText(p2, wxID_ANY,
        "EXTEND STAY SYSTEM", wxPoint(120,15));
    title->SetForegroundColour(wxColour("#2ec4b6"));

    wxStaticText* info = new wxStaticText(p2, wxID_ANY,
        "", wxPoint(30,60), wxSize(360,120));
    info->SetForegroundColour(*wxWHITE);

    int base = 0;

    for (int i = 0; i < sys.hotelCount; i++) {
        if (sys.hotels[i].name == b->hotel) {

            if (b->type == "Standard")
                base = sys.hotels[i].stdP;
            else if (b->type == "Deluxe")
                base = sys.hotels[i].delP;
            else if (b->type == "Luxury")
                base = sys.hotels[i].luxP;

            break;
        }
    }

    double roomExtra = base * extra;

    double facility = 0;
    if (b->wifi) facility += 1000 * extra;
    if (b->breakfast) facility += 2000 * extra;
    if (b->pool) facility += 3000 * extra;
    if (b->gym) facility += 1500 * extra;
    if (b->spa) facility += 2500 * extra;
    if (b->bakery) facility += 800 * extra;

    double subtotal = roomExtra + facility;
    double tax = subtotal * 0.05;
    double extraCost = subtotal + tax;

    double newTotal = b->total + extraCost;

    wxString msg;
    msg << "Extra Nights: " << extra << "\n";
    msg << "Extra Cost: Rs " << extraCost << "\n";
    msg << "Old Total: Rs " << b->total << "\n";
    msg << "New Total: Rs " << newTotal;

    info->SetLabel(msg);


    wxButton* confirm = new wxButton(p2, wxID_ANY,
        "Confirm Extension", wxPoint(130,200));

    confirm->Bind(wxEVT_BUTTON, [=](wxCommandEvent&) mutable {

        b->rooms += extra;
        b->total = newTotal;

        sys.saveBookings();

        wxMessageBox("Extension Successful!\nBill updated.");

        f->Close();
    });

    f->Show();
});
    }

    void openAdd(wxCommandEvent&);
    void openBook(wxCommandEvent&);
    void goBack(wxCommandEvent&);
};
                         	
class ReceiptFrame : public wxFrame {
public:
    ReceiptFrame(Booking b)
        : wxFrame(NULL, wxID_ANY, "Invoice",
                  wxDefaultPosition, wxSize(450,500)) {

        wxPanel* p = new wxPanel(this);
        p->SetBackgroundColour(wxColour("#0f172a"));

        auto styleText = [&](string t, int y) {
            wxStaticText* s = new wxStaticText(
                p, wxID_ANY, t, wxPoint(20,y));

            s->SetForegroundColour(*wxWHITE);
            s->SetFont(wxFont(10, wxFONTFAMILY_SWISS,
                              wxFONTSTYLE_NORMAL,
                              wxFONTWEIGHT_BOLD));
        };

        styleText("HOTEL HUB INVOICE", 20);

        wxString inv;
        inv << "ID: " << b.id << "\n";
        inv << "Guest: " << b.guest << "\n\n";

        inv << "Room Price: " << b.roomPrice << "\n";
        inv << "Facilities: " << b.facilityPrice << "\n";
        inv << "Tax (5%): " << b.tax << "\n\n";
        inv << "TOTAL: " << b.total << "\n";

        wxStaticText* text = new wxStaticText(
            p, wxID_ANY, inv, wxPoint(20,80));

        text->SetForegroundColour(wxColour("#2ec4b6"));

        wxButton* next = new wxButton(p, wxID_ANY,
            "Next", wxPoint(120,400));

     next->Bind(wxEVT_BUTTON, [this](wxCommandEvent&) {

    GoodbyeFrame* g = new GoodbyeFrame(
        "Thank you for choosing Hotel Hub!\nYour booking is confirmed."
    );

    g->Show();
    this->Close();
});
    }
};

int toIntDate(string d) {
    int day = stoi(d.substr(0,2));
    int mon = stoi(d.substr(3,2));
    int year = stoi(d.substr(6,4));
    return year * 10000 + mon * 100 + day;
}

bool overlap(string in1, string out1, string in2, string out2) {
    int a1 = toIntDate(in1);
    int a2 = toIntDate(out1);
    int b1 = toIntDate(in2);
    int b2 = toIntDate(out2);

    return !(a2 <= b1 || a1 >= b2);
}

int getDays(string inDate, string outDate) {
    int inDay = stoi(inDate.substr(0,2));
    int inMon = stoi(inDate.substr(3,2));
    int inYear = stoi(inDate.substr(6,4));

    int outDay = stoi(outDate.substr(0,2));
    int outMon = stoi(outDate.substr(3,2));
    int outYear = stoi(outDate.substr(6,4));

    return (outYear - inYear) * 365 +
           (outMon - inMon) * 30 +
           (outDay - inDay);
}

class BookFrame : public wxFrame {
public:
 bool available = false; 
    BookFrame() : wxFrame(nullptr, wxID_ANY, "BOOK", wxDefaultPosition, wxSize(600,600)) {

        wxPanel* p = new wxPanel(this);
        p->SetBackgroundColour(wxColour("#1e1e2f"));

        auto L = [&](string t, int x, int y){
            wxStaticText* s = new wxStaticText(p, wxID_ANY, t, wxPoint(x,y));
            s->SetForegroundColour(*wxWHITE);
        };

        L("Guest:",30,20);
        L("City:",30,60);
        L("Hotel:",30,100);
        L("Type:",30,140);
        L("Check-in (DD/MM/YYYY):",30,180);
        L("Check-out (DD/MM/YYYY):",30,220);
        L("Facilities:",30,260);

        wxTextCtrl* guest = new wxTextCtrl(p, wxID_ANY, "", wxPoint(200,20));
        wxChoice* city = new wxChoice(p, wxID_ANY, wxPoint(200,60));
        wxChoice* hotel = new wxChoice(p, wxID_ANY, wxPoint(200,100));
        wxStaticText* info = new wxStaticText(p, wxID_ANY, "", wxPoint(350,60), wxSize(220,350));
info->SetForegroundColour(wxColour("#2ec4b6"));
hotel->Bind(wxEVT_CHOICE, [=](wxCommandEvent&) {

    string selectedHotel = hotel->GetStringSelection().ToStdString();

    for (int i = 0; i < sys.hotelCount; i++) {

        if (sys.hotels[i].name == selectedHotel) {

            wxString details;
            
            details << "  " << sys.hotels[i].name << "\n";
            details << "  " << sys.hotels[i].city << "\n\n";

            details << "\nESTIMATED TOTAL (1 night)\n";
details << "Standard: " << sys.hotels[i].stdP << "\n";
details << "Deluxe: " << sys.hotels[i].delP << "\n";
details << "Luxury: " << sys.hotels[i].luxP << "\n";

details << "\nREVIEWS\n";

string hname = sys.hotels[i].name;

if (hname == "Pearl Continental") {
    details << "Excellent service\nClean rooms\nGreat food\n";
}
else if (hname == "Serena") {
    details << "Luxury stay\nAmazing view\nPremium comfort\n";
}
else if (hname == "Marriott") {
    details << "Very professional staff\nGood breakfast\nComfortable stay\n";
}
else {
    details << "Good hotel\nClean environment\nHelpful staff\n";
}
            
            info->SetLabel(details);
        }
    }
});

city->Bind(wxEVT_CHOICE, [=](wxCommandEvent&) {

    hotel->Clear();

    wxString sel = city->GetStringSelection();
    if (sel.IsEmpty()) return;

    string selectedCity = sel.ToStdString();

    int count = 0;

    for (int i = 0; i < sys.hotelCount; i++) {

        if (sys.hotels[i].city == selectedCity) {
            hotel->Append(sys.hotels[i].name);
            count++;
        }

        if (count == 6) break;  
    }
});
        wxChoice* type = new wxChoice(p, wxID_ANY, wxPoint(200,140));

        type->Append("Standard");
        type->Append("Deluxe");
        type->Append("Luxury");

        wxTextCtrl* in = new wxTextCtrl(p, wxID_ANY, "", wxPoint(200,180));
        wxTextCtrl* out = new wxTextCtrl(p, wxID_ANY, "", wxPoint(200,220));
        auto styleCheck = [&](wxCheckBox* c) {
    c->SetForegroundColour(wxColour("#2ec4b6"));  
    c->SetBackgroundColour(wxColour("#1e1e2f")); 
    c->SetFont(wxFont(10, wxFONTFAMILY_SWISS,
                      wxFONTSTYLE_NORMAL,
                      wxFONTWEIGHT_BOLD));
};

wxCheckBox* wifi = new wxCheckBox(p, wxID_ANY, "WiFi", wxPoint(200,260));
styleCheck(wifi);

wxCheckBox* breakfast = new wxCheckBox(p, wxID_ANY, "Breakfast", wxPoint(200,290));
styleCheck(breakfast);

wxCheckBox* pool = new wxCheckBox(p, wxID_ANY, "Pool", wxPoint(200,320));
styleCheck(pool);

wxCheckBox* gym = new wxCheckBox(p, wxID_ANY, "Gym", wxPoint(200,350));
styleCheck(gym);

wxCheckBox* spa = new wxCheckBox(p, wxID_ANY, "Spa", wxPoint(200,380));
styleCheck(spa);

wxCheckBox* bakery = new wxCheckBox(p, wxID_ANY, "Bakery", wxPoint(200,410));
styleCheck(bakery);

        city->Append("Karachi");
        city->Append("Islamabad");
        city->Append("Lahore");
        for (int i = 0; i < sys.hotelCount; i++) {
    hotel->Append(sys.hotels[i].name);
}

        auto validDate = [&](string d) {
            if (d.size() != 10) return false;
            if (d[2] != '/' || d[5] != '/') return false;

            for (int i = 0; i < 10; i++)
                if (i != 2 && i != 5 && !isdigit(d[i])) return false;

            int day = stoi(d.substr(0,2));
            int mon = stoi(d.substr(3,2));
            int year = stoi(d.substr(6,4));

            return !(day < 1 || day > 31 || mon < 1 || mon > 12 || year < 2020 || year > 2100);
        };

        wxButton* confirm = new wxButton(p, wxID_ANY, "CONFIRM", wxPoint(200,480));

confirm->Bind(wxEVT_BUTTON, [=](wxCommandEvent&) mutable {
		
	string selectedHotel = hotel->GetStringSelection().ToStdString();
    string inDate  = in->GetValue().ToStdString();
    string outDate = out->GetValue().ToStdString();

    if (!validDate(inDate) || !validDate(outDate)) {
        wxMessageBox("Invalid date format! Use DD/MM/YYYY");
        return;
    }

    if (getDays(inDate, outDate) < 1) {
        wxMessageBox("Check-out must be after check-in!");
        return;
    }
 
    for (int i = 0; i < sys.bookingCount; i++) {
        if (sys.bookings[i].hotel == selectedHotel) {
            if (overlap(inDate, outDate,
                        sys.bookings[i].inDate,
                        sys.bookings[i].outDate)) {

                wxMessageBox(
                    "Sorry!Room in " + selectedHotel +
                    " is NOT available\nfrom " + inDate +
                    " to " + outDate +
                    "\nPlease choose different dates.",
                    "Not Available"
                );
                return;
            }
        }
    }

    Booking b;
    b.id = sys.nextID++;
	
b.id = sys.nextID++;
b.guest = guest->GetValue().ToStdString();
b.city = city->GetStringSelection().ToStdString();
b.hotel = hotel->GetStringSelection().ToStdString();
b.type = type->GetStringSelection().ToStdString();

b.inDate = in->GetValue().ToStdString();
b.outDate = out->GetValue().ToStdString();

b.wifi = wifi->IsChecked();
b.breakfast = breakfast->IsChecked();
b.pool = pool->IsChecked();
b.gym = gym->IsChecked();
b.spa = spa->IsChecked();
b.bakery = bakery->IsChecked();

b.rooms = 1;

b.days = getDays(b.inDate, b.outDate);

if (b.days < 1) {
    wxMessageBox("Invalid stay duration!");
    return;
}

    int base = 0;
    for (int i = 0; i < sys.hotelCount; i++) {
        if (sys.hotels[i].name == b.hotel) {

            if (b.type == "Standard") base = sys.hotels[i].stdP;
            else if (b.type == "Deluxe") base = sys.hotels[i].delP;
            else if (b.type == "Luxury") base = sys.hotels[i].luxP;

            break;
        }
    }

  b.pricePerNight = base;
double room = base * b.rooms * b.days;

    double facility = 0;
    if (b.wifi) facility += 1000;
    if (b.breakfast) facility += 2000;
    if (b.pool) facility += 3000;
    if (b.gym) facility += 1500;
    if (b.spa) facility += 2500;
    if (b.bakery) facility += 800;
    double subtotal = room + facility;
    double tax = subtotal * 0.05;
    b.roomPrice = room;
    b.facilityPrice = facility;
    b.tax = tax;
    b.total = subtotal + tax;
    sys.bookings[sys.bookingCount++] = b;
    sys.saveBookings();
    ReceiptFrame* r = new ReceiptFrame(b);
    r->Show();
    Close(); 
});
        wxButton* back = new wxButton(p, wxID_ANY, "BACK", wxPoint(300,480));
        back->Bind(wxEVT_BUTTON, [&](wxCommandEvent&){ Close(); });    
    }
};
void WelcomeFrame::goMenu(wxCommandEvent&) { (new MenuFrame())->Show(); Close(); }
void MenuFrame::openAdd(wxCommandEvent&) { (new AddHotelFrame())->Show(); }
void MenuFrame::openBook(wxCommandEvent&) { (new BookFrame())->Show(); }
void MenuFrame::goBack(wxCommandEvent&) { Close(); }
class App : public wxApp {
public:
bool OnInit() {	
	sys.loadHotels();
    sys.loadBookings();
    sys.loadReviews();
if (sys.hotelCount == 0)
    sys.seed();
sys.seedGifts();  
    wxFrame* f = new WelcomeFrame();
    f->Show();
    SetTopWindow(f);

    return true;
}
};
wxIMPLEMENT_APP(App);