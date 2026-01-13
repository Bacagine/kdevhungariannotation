/**
 * @file kdevhungarianvalidator.cpp
 *
 * @brief Hungarian Notation Check
 *
 * @author Gustavo Bacagine <gustavo.bacagine@protonmail.com>
 *
 * @date Jan 2026
 */

#include "kdevhungarianvalidator.h"

// TODO: Make it dinamic
HungarianValidator::HungarianValidator() {
  this->prefixes.insert(QStringLiteral("i")  , QStringLiteral("int"));
  this->prefixes.insert(QStringLiteral("l")  , QStringLiteral("long"));
  this->prefixes.insert(QStringLiteral("f")  , QStringLiteral("float"));
  this->prefixes.insert(QStringLiteral("d")  , QStringLiteral("double"));
  this->prefixes.insert(QStringLiteral("ch") , QStringLiteral("char"));
  this->prefixes.insert(QStringLiteral("sz") , QStringLiteral("char []"));
  this->prefixes.insert(QStringLiteral("psz"), QStringLiteral("char *"));
  this->prefixes.insert(QStringLiteral("p")  , QStringLiteral("pointer"));
}

bool HungarianValidator::isValid(const QString& name, QString* expectedType) const {
  QStringList keys = prefixes.keys();
  std::sort(keys.begin(), keys.end(),
            [](const QString& a, const QString& b) {
              return a.length() > b.length();
            });
  for (const auto& key : keys) {
    if (name.startsWith(key)) {
      if (expectedType)
        *expectedType = prefixes[key];
      return true;
    }
  }
  return false;
}

