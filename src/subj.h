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
  const ItemType type;
  std::string description;

 protected:
  explicit Base(ItemType item_type);
  bool InputDescription();

 public:
  static Base* Create(ItemType type);
  ItemType GetType() const;
  const std::string& GetDescription() const;
  std::string GetNodeName() const;
  void Input();
  void Print() const;
};

class SubjList : public List {
 public:
  Base* GetItem(int index) const;
  Base* Remove(int index);
  void Print() const;
  void PrintType(ItemType type) const;
  void Find(const std::string& keyword) const;
  void Sort();
};

void Menu(SubjList& list);

#endif
