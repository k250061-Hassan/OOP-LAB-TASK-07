#include <iostream>
#include <vector>

using namespace std;

class Media {
protected:
    string title;
    string publicationDate;
    int uniqueID;
    string publisher;
    bool isCheckedOut;

public:
    Media(string t, string date, int id, string pub)
        : title(t), publicationDate(date), uniqueID(id), publisher(pub), isCheckedOut(false) {}

    virtual void displayInfo() {
        cout << "Title: " << title << endl;
        cout << "Publication Date: " << publicationDate << endl;
        cout << "ID: " << uniqueID << endl;
        cout << "Publisher: " << publisher << endl;
    }

    void checkOut() {
        if(!isCheckedOut){
            isCheckedOut = true;
            cout << title << " has been checked out.\n";
        }
        else
            cout << "Item already checked out.\n";
    }

    void returnItem() {
        if(isCheckedOut){
            isCheckedOut = false;
            cout << title << " has been returned.\n";
        }
        else
            cout << "Item was not checked out.\n";
    }

    string getTitle() { return title; }
};


class Book : public Media {
private:
    string author;
    string ISBN;
    int numberOfPages;

public:
    Book(string t, string date, int id, string pub,
         string a, string isbn, int pages)
        : Media(t,date,id,pub), author(a), ISBN(isbn), numberOfPages(pages) {}

    void displayInfo() override {
        Media::displayInfo();
        cout << "Author: " << author << endl;
        cout << "ISBN: " << ISBN << endl;
        cout << "Pages: " << numberOfPages << endl;
    }

    string getAuthor() { return author; }
};


class DVD : public Media {
private:
    string director;
    int duration;
    string rating;

public:
    DVD(string t, string date, int id, string pub,
        string dir, int dur, string rate)
        : Media(t,date,id,pub), director(dir), duration(dur), rating(rate) {}

    void displayInfo() override {
        Media::displayInfo();
        cout << "Director: " << director << endl;
        cout << "Duration: " << duration << " minutes\n";
        cout << "Rating: " << rating << endl;
    }
};


class CD : public Media {
private:
    string artist;
    int numberOfTracks;
    string genre;

public:
    CD(string t, string date, int id, string pub,
       string art, int tracks, string g)
        : Media(t,date,id,pub), artist(art), numberOfTracks(tracks), genre(g) {}

    void displayInfo() override {
        Media::displayInfo();
        cout << "Artist: " << artist << endl;
        cout << "Tracks: " << numberOfTracks << endl;
        cout << "Genre: " << genre << endl;
    }
};


class Magazine : public Media {
private:
    int issueNumber;

public:
    Magazine(string t, string date, int id, string pub, int issue)
        : Media(t,date,id,pub), issueNumber(issue) {}

    void displayInfo() override {
        Media::displayInfo();
        cout << "Issue Number: " << issueNumber << endl;
    }
};


class Library {
private:
    vector<Media*> items;

public:
    void addMedia(Media* m) {
        items.push_back(m);
    }

    void search(string title) {
        cout << "\nSearching by Title...\n";
        for(auto m : items)
            if(m->getTitle() == title)
                m->displayInfo();
    }

    void search(string author, bool byAuthor) {
        cout << "\nSearching by Author...\n";
        for(auto m : items){
            Book* b = dynamic_cast<Book*>(m);
            if(b && b->getAuthor() == author)
                b->displayInfo();
        }
    }
};


int main() {

    Library lib;

    Book b1("C++ Programming","2020",101,"Pearson","Bjarne Stroustrup","12345",800);
    DVD d1("Inception","2010",201,"Warner Bros","Christopher Nolan",148,"PG-13");
    CD c1("Thriller","1982",301,"Sony","Michael Jackson",9,"Pop");
    Magazine m1("Tech Monthly","2024",401,"TechPress",12);

    lib.addMedia(&b1);
    lib.addMedia(&d1);
    lib.addMedia(&c1);
    lib.addMedia(&m1);

    cout << "\n--- Display Book ---\n";
    b1.displayInfo();

    cout << "\n--- Checkout Book ---\n";
    b1.checkOut();
    b1.returnItem();

    lib.search("C++ Programming");
    lib.search("Bjarne Stroustrup", true);

    return 0;
}