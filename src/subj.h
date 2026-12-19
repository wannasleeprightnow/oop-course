#ifndef SUBJ_H
#define SUBJ_H

#include <string>
#include <vector>

#include "list.h"

enum ItemType {
  IT_INTERNET = 1,
  IT_LOCAL_NETWORK,
  IT_LOCAL_RESOURCE,
  IT_EMAIL
};

extern const std::vector<std::string> TypeName;

class Base : public Item {
 private:
  std::string description;

 protected:
  bool InputDescription();

 public:
  static Base* Create(ItemType type);
  virtual ItemType GetType() const = 0;
  const std::string& GetDescription() const;
  virtual std::string GetNodeName() const = 0;
  virtual bool Input() = 0;
  virtual void Print() const = 0;
  int operator>(const Base& other) const;
  int operator==(const std::string& keyword) const;
};

class SubjList : public List {
 public:
  Base* GetItem(int index) const;
  Base* Remove(int index);
  Base& operator[](int index);
  const Base& operator[](int index) const;
  void Print() const;
  void PrintType(ItemType type) const;
  void Find(const std::string& keyword) const;
  void Sort();
  void Menu();
};

#endif
