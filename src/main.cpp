#include <iostream>
#include <memory>
#include <sstream>
#include <string>

#include "subj.h"

static bool ReadInt(const char* prompt, int& value) {
  std::string line;
  while (true) {
    std::cout << prompt;
    if (!std::getline(std::cin, line)) {
      return false;
    }
    std::istringstream input(line);
    if (input >> value) {
      input >> std::ws;
      if (input.eof()) {
        return true;
      }
    }
    std::cout << "Input an integer.\n";
  }
}

static bool SelectType(ItemType& type) {
  while (true) {
    std::cout << "Select address type:\n";
    for (int index = 1; index <= 4; ++index) {
      std::cout << index << ". " << TypeName[index] << '\n';
    }
    int value;
    if (!ReadInt("Input type: ", value)) {
      return false;
    }
    if (value >= 1 && value <= 4) {
      type = static_cast<ItemType>(value);
      return true;
    }
    std::cout << "Invalid type.\n";
  }
}

static std::unique_ptr<Base> CreateFromMenu() {
  ItemType type;
  if (!SelectType(type)) {
    return nullptr;
  }
  std::unique_ptr<Base> address(Base::Create(type));
  if (!address->Input()) {
    return nullptr;
  }
  return address;
}

static void Menu(SubjList& list) {
  while (true) {
    std::cout << "\n========== MENU ==========\n"
                 "1. Add address\n"
                 "2. Insert address\n"
                 "3. Delete address at index\n"
                 "4. Remove address at index\n"
                 "5. Find by keyword in description\n"
                 "6. Sort by node name\n"
                 "7. Print all addresses\n"
                 "8. Print addresses of a type\n"
                 "9. Count\n"
                 "10. Get address at index\n"
                 "11. Get index by pointer\n"
                 "12. Edit address at index\n"
                 "13. Clear list\n"
                 "0. Exit\n"
                 "==========================\n";
    int choice;
    if (!ReadInt("Input choice: ", choice) || choice == 0) {
      return;
    }

    int index = 0;
    if (choice == 2 || choice == 3 || choice == 4 || choice == 10 ||
        choice == 12) {
      if (!ReadInt("Input index: ", index)) {
        return;
      }
    }

    switch (choice) {
      case 1:
      case 2: {
        std::unique_ptr<Base> address = CreateFromMenu();
        if (!address) {
          return;
        }
        if (choice == 1) {
          list.Add(address.release());
          std::cout << "Address added.\n";
        } else {
          list.Insert(index, address.release());
          std::cout << "Address inserted.\n";
        }
        break;
      }
      case 3:
        if (list.GetItem(index) == nullptr) {
          std::cout << "Address not found.\n";
        } else {
          list.Delete(index);
          std::cout << "Address deleted.\n";
        }
        break;
      case 4: {
        std::unique_ptr<Base> address(list.Remove(index));
        if (!address) {
          std::cout << "Address not found.\n";
        } else {
          address->Print();
          std::cout << "Address removed.\n";
        }
        break;
      }
      case 5: {
        std::string keyword;
        std::cout << "Input keyword: ";
        if (!std::getline(std::cin, keyword)) {
          return;
        }
        list.Find(keyword);
        break;
      }
      case 6:
        list.Sort();
        std::cout << "List sorted by node name.\n";
        break;
      case 7:
        list.Print();
        break;
      case 8: {
        ItemType type;
        if (!SelectType(type)) {
          return;
        }
        list.PrintType(type);
        break;
      }
      case 9:
        std::cout << "Number of addresses: " << list.Count() << '\n';
        break;
      case 10: {
        Base* address = list.GetItem(index);
        if (address == nullptr) {
          std::cout << "Address not found.\n";
        } else {
          std::cout << "Item pointer: " << static_cast<Item*>(address) << '\n';
          address->Print();
        }
        break;
      }
      case 11: {
        std::string line;
        std::cout << "Input pointer (0x...): ";
        if (!std::getline(std::cin, line)) {
          return;
        }
        std::istringstream input(line);
        void* pointer = nullptr;
        if (!(input >> pointer) || !(input >> std::ws).eof()) {
          std::cout << "Invalid pointer.\n";
          break;
        }
        std::cout << "Index: " << list.GetIndex(static_cast<Item*>(pointer))
                  << '\n';
        break;
      }
      case 12: {
        Base* address = list.GetItem(index);
        if (address == nullptr) {
          std::cout << "Address not found.\n";
          break;
        }
        std::unique_ptr<Base> replacement(Base::Create(address->GetType()));
        if (!replacement->Input()) {
          return;
        }
        list.Delete(index);
        list.Insert(index, replacement.release());
        std::cout << "Address updated.\n";
        break;
      }
      case 13:
        list.Clear();
        std::cout << "List cleared.\n";
        break;
      default:
        std::cout << "Invalid choice.\n";
        break;
    }
  }
}

int main() {
  SubjList list;
  Menu(list);
  return 0;
}
