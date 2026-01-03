
#include <iostream>

using namespace std;

class Gun{
  protected:
  int rounds;
  int capacity;
  int currentAmmo;
  
  public:
  Gun(int capacity, int rounds) {
      this->capacity = (capacity > 0) ? capacity : 1;
      currentAmmo = min(capacity, rounds);
      this->rounds = rounds - currentAmmo;
  }
  
  void fire() {
      cout << "Fire clicked: ";
      
      if(currentAmmo == 0 && rounds == 0) {
          cout << "No more rounds.\n";
          return;
      }
      
      if(currentAmmo == 0) {
          reload();
          return;
      }
      
      currentAmmo --;
      showAmmo();
  }
  
  void reload() {
      int needed = capacity - currentAmmo;
      int bulletsToLoad = min(needed, rounds);
      
      if(currentAmmo == capacity) {
          cout << "Magazine is full!" << "\n";
          return;
      }
      
      if(rounds == 0) {
          cout << "No more rounds.\n";
          return;
      }
      
      cout << "Reloading..." << "\n";
      
      currentAmmo += bulletsToLoad;
      rounds -= bulletsToLoad;
     
      showAmmo();
  }
  
  void showAmmo() {
      cout << currentAmmo << "/" << rounds << "\n";
  }
};

int main() {
    Gun myGun(6, 12);

    myGun.fire();
    myGun.fire();
    myGun.reload();

    return 0;
}
