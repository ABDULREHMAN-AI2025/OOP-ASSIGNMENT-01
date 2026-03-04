#include <iostream>
#include <string>
using namespace std;

class Engine
{
    string engineType;
    int horsepower;
    float displacement;
    bool turboCharged;
    string fuelCategory;
    const string engineOrigin;

public:
    Engine() : engineOrigin("Japan")
    {
        engineType = "V4";
        horsepower = 120;
        displacement = 1.6;
        turboCharged = false;
        fuelCategory = "Petrol";
    }

    Engine(string type, int hp, float disp, bool turbo, string fuel) : engineOrigin("Japan")
    {
        engineType = type;
        horsepower = hp;
        displacement = disp;
        turboCharged = turbo;
        fuelCategory = fuel;
    }

    Engine(const Engine &obj) : engineOrigin("Japan")
    {
        engineType = obj.engineType;
        horsepower = obj.horsepower;
        displacement = obj.displacement;
        turboCharged = obj.turboCharged;
        fuelCategory = obj.fuelCategory;
    }

    void startEngine() { cout << "Engine starting..." << endl; }
    void stopEngine() { cout << "Engine stopped." << endl; }
    void showSpecs() const { cout << "HP: " << horsepower << " | Type: " << engineType << " | Fuel: " << fuelCategory << " | Origin: " << engineOrigin << endl; }
    void checkHealth() const { cout << "Engine health: 95%" << endl; }
    int getHorsepower() const { return horsepower; }
    string getEngineType() const { return engineType; }
    string getFuelCategory() const { return fuelCategory; }
};

class User
{
protected:
    int id;
    string name;
    string email;
    string phone;
    const string origin;
    static int totalUsers;

public:
    User() : origin("Pakistan")
    {
        id = 0;
        name = "";
        email = "";
        phone = "";
        totalUsers++;
    }

    User(int i, string n, string e, string p) : origin("Pakistan")
    {
        id = i;
        name = n;
        email = e;
        phone = p;
        totalUsers++;
    }

    User(const User &obj) : origin("Pakistan")
    {
        id = obj.id;
        name = obj.name;
        email = obj.email;
        phone = obj.phone;
        totalUsers++;
    }

    virtual void printInfo() const { cout << "User: " << name << " | ID: " << id << endl; }
    void changeEmail(string newE) { email = newE; }
    void updatePhone(string newP) { phone = newP; }
    static int getCount() { return totalUsers; }
    string getName() const { return name; }
    int getID() const { return id; }
    string getEmail() const { return email; }
    virtual ~User() {}
};
int User::totalUsers = 0;

class Seller : public User
{
    float rating;
    int adsCount;
    string city;
    bool verified;
    int responseTime;

public:
    Seller() : User()
    {
        rating = 0;
        adsCount = 0;
        city = "";
        verified = false;
        responseTime = 0;
    }

    Seller(int i, string n, string e, string p, string c) : User(i, n, e, p)
    {
        rating = 5.0;
        adsCount = 0;
        city = c;
        verified = true;
        responseTime = 10;
    }

    Seller(const Seller &obj) : User(obj)
    {
        rating = obj.rating;
        adsCount = obj.adsCount;
        city = obj.city;
        verified = obj.verified;
        responseTime = obj.responseTime;
    }

    void incrementAds() { adsCount++; }
    void updateRating(float r) { rating = r; }
    void toggleVerify() { verified = !verified; }
    void printInfo() const { cout << "Seller: " << name << " | City: " << city << " | Rating: " << rating << " | Verified: " << (verified ? "Yes" : "No") << endl; }
    string getCity() const { return city; }
    float getRating() const { return rating; }
    bool isVerified() const { return verified; }
    int getAdsCount() const { return adsCount; }
};

class Review
{
    int rID;
    int rating;
    string text;
    int uID;
    string rDate;
    bool reported;
    const int maxRating;

public:
    Review() : maxRating(5)
    {
        rID = 0;
        rating = 0;
        text = "";
        uID = 0;
        rDate = "";
        reported = false;
    }

    Review(int id, int uid, string date) : maxRating(5)
    {
        rID = id;
        rating = 0;
        text = "";
        uID = uid;
        rDate = date;
        reported = false;
    }

    Review(const Review &obj) : maxRating(5)
    {
        rID = obj.rID;
        rating = obj.rating;
        text = obj.text;
        uID = obj.uID;
        rDate = obj.rDate;
        reported = obj.reported;
    }

    void post(int r, string t)
    {
        if (r >= 1 && r <= maxRating)
        {
            rating = r;
            text = t;
            cout << "Review posted!" << endl;
        }
        else
            cout << "Rating must be between 1 and " << maxRating << endl;
    }

    void report() { reported = true; }
    void edit(string t) { text = t; }
    void show() const { cout << rating << "/" << maxRating << " Stars: " << text << (reported ? " [Reported]" : "") << endl; }
    int getRating() const { return rating; }
    bool isReported() const { return reported; }
    Review &operator=(const Review &obj)
    {
        if (this != &obj)
        {
            rID = obj.rID;
            rating = obj.rating;
            text = obj.text;
            uID = obj.uID;
            rDate = obj.rDate;
            reported = obj.reported;
        }
        return *this;
    }
};

class Vehicle
{
    string make;
    string model;
    int year;
    double price;
    int mileage;
    Engine engineObj;
    const int chasisNo;

public:
    Vehicle(int ch) : chasisNo(ch)
    {
        make = "";
        model = "";
        year = 0;
        price = 0;
        mileage = 0;
    }

    Vehicle(int ch, string mk, string md, int y, double p, int mil) : chasisNo(ch)
    {
        make = mk;
        model = md;
        year = y;
        price = p;
        mileage = mil;
    }

    Vehicle(int ch, string mk, string md, int y, double p, int mil, Engine eng) : chasisNo(ch), engineObj(eng)
    {
        make = mk;
        model = md;
        year = y;
        price = p;
        mileage = mil;
    }

    void setPrice(double p) { price = p; }
    void addMileage(int m) { mileage += m; }
    void showDetails() const
    {
        cout << year << " " << make << " " << model << " | Price: Rs." << price << " | Mileage: " << mileage << " km" << endl;
        engineObj.showSpecs();
    }
    void comparePrice(double otherPrice) const
    {
        if (price < otherPrice)
            cout << make << " " << model << " is cheaper by Rs." << (otherPrice - price) << endl;
        else
            cout << make << " " << model << " is more expensive by Rs." << (price - otherPrice) << endl;
    }

    string getMake() const { return make; }
    string getModel() const { return model; }
    double getPrice() const { return price; }
    int getYear() const { return year; }
    int getMileage() const { return mileage; }
    int getChasisNo() const { return chasisNo; }
};

class CarListing
{
    int listID;
    Vehicle *carRef;
    Seller *owner;
    bool active;
    string postDate;
    Review reviews[3];
    int reviewCount;
    static int totalListings;

public:
    CarListing()
    {
        carRef = NULL;
        listID = 0;
        owner = NULL;
        active = false;
        postDate = "01-01-2026";
        reviewCount = 0;
        totalListings++;
    }

    CarListing(int id, Vehicle *v, Seller *s)
    {
        listID = id;
        carRef = v;
        owner = s;
        active = true;
        postDate = "04-03-2026";
        reviewCount = 0;
        totalListings++;
    }

    CarListing(const CarListing &obj)
    {
        carRef = obj.carRef;
        listID = obj.listID;
        owner = obj.owner;
        active = obj.active;
        postDate = obj.postDate;
        reviewCount = obj.reviewCount;
        for (int i = 0; i < reviewCount; i++)
            reviews[i] = obj.reviews[i];
        totalListings++;
    }

    void deactivate() { active = false; }
    void activate() { active = true; }
    void updateDate(string d) { postDate = d; }
    void addReview(Review r)
    {
        if (reviewCount < 3)
        {
            reviews[reviewCount++] = r;
            cout << "Review added to listing." << endl;
        }
    }
    void showReviews() const
    {
        cout << "Reviews for listing #" << listID << ":" << endl;
        for (int i = 0; i < reviewCount; i++)
            reviews[i].show();
    }
    void display() const
    {
        if (carRef && active)
        {
            cout << "[Listing #" << listID << " | " << postDate << "]" << endl;
            carRef->showDetails();
            if (owner)
                cout << "  Seller: " << owner->getName() << " | " << owner->getCity() << endl;
            cout << endl;
        }
    }

    bool isActive() const { return active; }
    Vehicle *const getVehicle() const { return carRef; }
    int getListID() const { return listID; }
    static int getListingCount() { return totalListings; }

    CarListing &operator=(const CarListing &obj)
    {
        if (this != &obj)
        {
            carRef = obj.carRef;
            listID = obj.listID;
            owner = obj.owner;
            active = obj.active;
            postDate = obj.postDate;
            reviewCount = obj.reviewCount;
            for (int i = 0; i < reviewCount; i++)
                reviews[i] = obj.reviews[i];
        }
        return *this;
    }
};
int CarListing::totalListings = 0;

class Buyer : public User
{
    Vehicle *favs[5];
    int favIndex;
    double maxBudget;
    string area;
    bool premiumMember;

public:
    Buyer() : User()
    {
        favIndex = 0;
        maxBudget = 0;
        area = "";
        premiumMember = false;
        for (int i = 0; i < 5; i++)
            favs[i] = NULL;
    }

    Buyer(int i, string n, string e, string p) : User(i, n, e, p)
    {
        favIndex = 0;
        maxBudget = 1000000;
        area = "Karachi";
        premiumMember = true;
        for (int i = 0; i < 5; i++)
            favs[i] = NULL;
    }

    Buyer(const Buyer &obj) : User(obj)
    {
        favIndex = obj.favIndex;
        maxBudget = obj.maxBudget;
        area = obj.area;
        premiumMember = obj.premiumMember;
        for (int i = 0; i < 5; i++)
            favs[i] = obj.favs[i];
    }

    void addFav(Vehicle *v)
    {
        if (favIndex < 5)
        {
            favs[favIndex++] = v;
            cout << "Added to favorites: " << v->getMake() << " " << v->getModel() << endl;
        }
    }
    void showFavs() const
    {
        cout << "--- " << name << "'s Favorites ---" << endl;
        for (int i = 0; i < favIndex; i++)
            if (favs[i])
                favs[i]->showDetails();
    }
    void setBudget(double b) { maxBudget = b; }
    void upgrade() { premiumMember = true; }
    void removeFav(int index)
    {
        if (index >= 0 && index < favIndex)
        {
            for (int i = index; i < favIndex - 1; i++)
                favs[i] = favs[i + 1];
            favs[--favIndex] = NULL;
            cout << "Removed from favorites." << endl;
        }
    }
    void printInfo() const { cout << "Buyer: " << name << " | Budget: Rs." << maxBudget << " | Area: " << area << endl; }
    double getBudget() const { return maxBudget; }
    bool isPremium() const { return premiumMember; }
};

class Message
{
    int mID;
    string msgContent;
    int fromID;
    int toID;
    string time;
    bool read;
    const string platform;

public:
    Message() : platform("PakWheels")
    {
        mID = 0;
        msgContent = "";
        fromID = 0;
        toID = 0;
        time = "";
        read = false;
    }

    Message(int id, string c, int f, int t) : platform("PakWheels")
    {
        mID = id;
        msgContent = c;
        fromID = f;
        toID = t;
        time = "12:00";
        read = false;
    }

    Message(const Message &obj) : platform("PakWheels")
    {
        mID = obj.mID;
        msgContent = obj.msgContent;
        fromID = obj.fromID;
        toID = obj.toID;
        time = obj.time;
        read = obj.read;
    }

    void send() const { cout << "[" << platform << "] User#" << fromID << " -> User#" << toID << ": " << msgContent << endl; }
    void markAsRead() { read = true; }
    void clearMsg() { msgContent = ""; }
    void setTime(string t) { time = t; }
    bool isRead() const { return read; }
    string getContent() const { return msgContent; }
};

class Admin : public User
{
    int rank;
    string dept;
    int logs;
    bool online;
    string shift;

public:
    Admin() : User(999, "Admin", "admin@pakwheels.com", "0300-0000000")
    {
        rank = 1;
        dept = "Support";
        logs = 0;
        online = true;
        shift = "Day";
    }

    Admin(int i, string n, string e, string p, string d) : User(i, n, e, p)
    {
        rank = 1;
        dept = d;
        logs = 0;
        online = true;
        shift = "Day";
    }

    Admin(const Admin &obj) : User(obj)
    {
        rank = obj.rank;
        dept = obj.dept;
        logs = obj.logs;
        online = obj.online;
        shift = obj.shift;
    }

    void approve(CarListing &cl)
    {
        cl.activate();
        logs++;
        cout << "Listing approved." << endl;
    }
    void remove(CarListing &cl)
    {
        cl.deactivate();
        logs++;
        cout << "Listing removed." << endl;
    }
    void changeShift(string s) { shift = s; }
    void printInfo() const { cout << "Admin: " << name << " | Dept: " << dept << " | Logs: " << logs << endl; }
    int getLogs() const { return logs; }
    string getShift() const { return shift; }
    bool isOnline() const { return online; }
};

class Marketplace
{
    CarListing allAds[10];
    int adCount;
    const string webName;
    int totalSearches;
    bool isOpen;
    string location;

public:
    Marketplace() : webName("PakWheels")
    {
        adCount = 0;
        totalSearches = 0;
        isOpen = true;
        location = "Pakistan";
    }

    Marketplace(string loc) : webName("PakWheels")
    {
        adCount = 0;
        totalSearches = 0;
        isOpen = true;
        location = loc;
    }

    void addAd(CarListing cl)
    {
        if (adCount < 10)
        {
            allAds[adCount++] = cl;
            cout << "Listing added!" << endl;
        }
        else
            cout << "No more space." << endl;
    }

    void searchByBrand(string brand)
    {
        totalSearches++;
        cout << "\nResults for brand: " << brand << endl;
        bool found = false;
        for (int i = 0; i < adCount; i++)
        {
            if (allAds[i].getVehicle() && allAds[i].isActive())
            {
                if (allAds[i].getVehicle()->getMake() == brand)
                {
                    allAds[i].display();
                    found = true;
                }
            }
        }
        if (!found)
            cout << "Nothing found." << endl;
    }

    void searchByModel(string model)
    {
        totalSearches++;
        cout << "\nResults for model: " << model << endl;
        bool found = false;
        for (int i = 0; i < adCount; i++)
        {
            if (allAds[i].getVehicle() && allAds[i].isActive())
            {
                if (allAds[i].getVehicle()->getModel() == model)
                {
                    allAds[i].display();
                    found = true;
                }
            }
        }
        if (!found)
            cout << "Nothing found." << endl;
    }

    void filterByPrice(double maxPrice) const
    {
        cout << "\nListings under Rs." << maxPrice << ":" << endl;
        for (int i = 0; i < adCount; i++)
        {
            if (allAds[i].getVehicle() && allAds[i].isActive())
                if (allAds[i].getVehicle()->getPrice() <= maxPrice)
                    allAds[i].display();
        }
    }

    void filterByYear(int minYear) const
    {
        cout << "\nListings from " << minYear << " onwards:" << endl;
        for (int i = 0; i < adCount; i++)
        {
            if (allAds[i].getVehicle() && allAds[i].isActive())
                if (allAds[i].getVehicle()->getYear() >= minYear)
                    allAds[i].display();
        }
    }

    void filterByMileage(int maxMileage) const
    {
        cout << "\nListings under " << maxMileage << " km:" << endl;
        for (int i = 0; i < adCount; i++)
        {
            if (allAds[i].getVehicle() && allAds[i].isActive())
                if (allAds[i].getVehicle()->getMileage() <= maxMileage)
                    allAds[i].display();
        }
    }

    void updateAd(int listID, double newPrice)
    {
        for (int i = 0; i < adCount; i++)
        {
            if (allAds[i].getListID() == listID && allAds[i].getVehicle())
            {
                allAds[i].getVehicle()->setPrice(newPrice);
                cout << "Price updated for listing #" << listID << endl;
                return;
            }
        }
        cout << "Listing not found." << endl;
    }

    void deleteAd(int listID)
    {
        for (int i = 0; i < adCount; i++)
        {
            if (allAds[i].getListID() == listID)
            {
                allAds[i].deactivate();
                cout << "Listing #" << listID << " deleted." << endl;
                return;
            }
        }
    }

    void showAll() const
    {
        cout << "\n=== " << webName << " - Active Listings ===" << endl;
        for (int i = 0; i < adCount; i++)
            allAds[i].display();
    }

    CarListing &getListing(int index) { return allAds[index]; }
    int getAdCount() const { return adCount; }
    int getTotalSearches() const { return totalSearches; }
    string getLocation() const { return location; }
};

int main()
{
    Seller s1(101, "Ali Raza", "ali@gmail.com", "0333-1234567", "Karachi");
    Seller s2(102, "Usman Khan", "usman@gmail.com", "0300-02032112", "Lahore");

    Engine e1("V6", 200, 2.0, true, "Petrol");
    Engine e2("V4", 120, 1.3, false, "Petrol");

    Vehicle v1(786, "Honda", "Civic", 2024, 8200000, 0, e1);
    Vehicle v2(787, "Toyota", "Corolla", 2022, 5500000, 15000, e2);
    Vehicle v3(788, "Honda", "HR-V", 2023, 9800000, 5000, e1);

    CarListing l1(1, &v1, &s1);
    CarListing l2(2, &v2, &s2);
    CarListing l3(3, &v3, &s1);

    Marketplace pakwheels;
    pakwheels.addAd(l1);
    pakwheels.addAd(l2);
    pakwheels.addAd(l3);

    pakwheels.showAll();

    pakwheels.searchByBrand("Honda");
    pakwheels.searchByModel("Corolla");
    pakwheels.filterByPrice(6000000);
    pakwheels.filterByYear(2023);
    pakwheels.filterByMileage(10000);

    Buyer b1(201, "Hamza Ahmed", "hamza@gmail.com", "0311-1111111");
    b1.printInfo();
    b1.addFav(&v1);
    b1.addFav(&v2);
    b1.showFavs();

    Message m1(1, "Is the Civic still available?", b1.getID(), s1.getID());
    m1.send();
    m1.markAsRead();

    Message m2(2, "Can you negotiate on price?", b1.getID(), s1.getID());
    m2.send();

    Admin admin1(301, "Abdul", "abdul@pakwheels.com", "0333-0000000", "Listings");
    admin1.printInfo();
    admin1.remove(pakwheels.getListing(1));
    pakwheels.showAll();
    admin1.approve(pakwheels.getListing(1));
    pakwheels.showAll();

    pakwheels.updateAd(1, 7900000);
    pakwheels.deleteAd(3);
    pakwheels.showAll();

    Review r1(1, b1.getID(), "04-03-2026");
    r1.post(5, "Good seller, quick response.");
    r1.show();

    Review r2(2, b1.getID(), "04-03-2026");
    r2.post(7, "bad experience");

    pakwheels.getListing(0).addReview(r1);
    pakwheels.getListing(0).showReviews();

    cout << "\nTotal users: " << User::getCount() << endl;
    cout << "Total listings ever: " << CarListing::getListingCount() << endl;
    cout << "Total searches: " << pakwheels.getTotalSearches() << endl;

    return 0;
}