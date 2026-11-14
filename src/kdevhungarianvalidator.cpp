/**
 * @file kdevhungarianvalidator.cpp
 *
 * @brief Hungarian Notation Validator
 *
 * @author Gustavo Bacagine <gustavo.bacagine@protonmail.com>
 *
 * @date Jan 2026
 */

#include "kdevhungarianvalidator.h"
#include <language/duchain/types/integraltype.h>
#include <language/duchain/types/pointertype.h>
#include <language/duchain/types/arraytype.h>
#include <language/duchain/types/structuretype.h>
#include <language/duchain/types/functiontype.h>
#include <language/duchain/types/enumerationtype.h>

using namespace KDevelop;

// ---------------------------------------------------------------------------

HungarianValidator::HungarianValidator() {
  // Type/compound prefixes ordered longest-first so findTypePrefix picks the
  // longest match.  g and k modifiers are handled separately in extractPrefix.
  m_typePrefixes
    << QStringLiteral("pfn")   // function pointer
    << QStringLiteral("psz")   // pointer to string  (p + sz)
    << QStringLiteral("pst")   // pointer to struct  (p + st)
    << QStringLiteral("pun")   // pointer to union   (p + un)
    << QStringLiteral("ast")   // array of struct    (a + st)
    << QStringLiteral("aun")   // array of union     (a + un)
    << QStringLiteral("pch")   // pointer to char    (p + ch)
    << QStringLiteral("ach")   // array of char      (a + ch)
    << QStringLiteral("ai")    // array of int       (a + i)
    << QStringLiteral("af")    // array of float     (a + f)
    << QStringLiteral("ad")    // array of double    (a + d)
    << QStringLiteral("ab")    // array of bool      (a + b)
    << QStringLiteral("ae")    // array of enum      (a + e)
    << QStringLiteral("pf")    // FILE pointer
    << QStringLiteral("sz")    // string / char[]
    << QStringLiteral("st")    // struct
    << QStringLiteral("un")    // union
    << QStringLiteral("ch")    // char
    << QStringLiteral("b")     // bool
    << QStringLiteral("e")     // enum
    << QStringLiteral("i")     // int (also accepted for long by convention)
    << QStringLiteral("l")     // long (practical extension used in bookroom)
    << QStringLiteral("f")     // float
    << QStringLiteral("d")     // double
    << QStringLiteral("p")     // generic pointer
    << QStringLiteral("a")     // generic array
    << QStringLiteral("v");    // void (functions)
}

// ---------------------------------------------------------------------------

QString HungarianValidator::findTypePrefix(const QString& str) const {
  for (const QString& prefix : m_typePrefixes) {
    if (!str.startsWith(prefix)) continue;
    int pos = prefix.length();
    if (pos >= str.length()) continue;  // need at least one char after prefix
    QChar next = str[pos];
    if (next.isUpper() || next.isDigit()) return prefix;
    // Allow doubled single-char prefixes for loop counters (ii, jj, kk)
    if (prefix.length() == 1 && next.toLower() == prefix[0]) return prefix;
  }
  return QString();
}

// ---------------------------------------------------------------------------

PrefixInfo HungarianValidator::extractPrefix(const QString& name) const {
  PrefixInfo info;
  if (name.isEmpty()) return info;

  QString n = name;

  // --- Try global modifier 'g' ---
  if (n.startsWith(QLatin1Char('g')) && n.length() > 1) {
    QString afterG = n.mid(1);
    // After 'g' we expect: 'k' + typePrefix  OR  typePrefix directly
    bool nextIsConst = afterG.startsWith(QLatin1Char('k')) && afterG.length() > 1;
    QString lookAhead = nextIsConst ? afterG.mid(1) : afterG;
    if (!findTypePrefix(lookAhead).isEmpty()) {
      info.isGlobal = true;
      n = afterG;
    }
  }

  // --- Try const modifier 'k' ---
  if (n.startsWith(QLatin1Char('k')) && n.length() > 1) {
    if (!findTypePrefix(n.mid(1)).isEmpty()) {
      info.isConst = true;
      n = n.mid(1);
    }
  }

  // --- Extract type/compound prefix ---
  info.typeCompound = findTypePrefix(n);
  return info;
}

// ---------------------------------------------------------------------------

static QString baseTypePrefixFromIntegral(const IntegralType::Ptr& integral) {
  if (!integral) return QString();
  quint32 mods = integral->modifiers();
  bool ll  = mods & AbstractType::LongLongModifier;
  bool lng = mods & AbstractType::LongModifier;

  switch (integral->dataType()) {
    case IntegralType::TypeBoolean:  return QStringLiteral("b");
    case IntegralType::TypeChar:     return QStringLiteral("ch");
    case IntegralType::TypeShort:    return QStringLiteral("i");
    case IntegralType::TypeInt:
      if (ll)  return QStringLiteral("l");   // long long → l (closest fit)
      if (lng) return QStringLiteral("l");   // long → l
      return QStringLiteral("i");
    case IntegralType::TypeLong:     return QStringLiteral("l");
    case IntegralType::TypeFloat:    return QStringLiteral("f");
    case IntegralType::TypeDouble:   return QStringLiteral("d");
    case IntegralType::TypeVoid:     return QStringLiteral("v");
    default: break;
  }
  return QStringLiteral("i");  // fallback for unknown integral types
}

// ---------------------------------------------------------------------------

QString HungarianValidator::prefixForType(const AbstractType::Ptr& type,
                                           bool isUnion) const {
  if (!type) return QString();

  // --- Enumeration (must check before IntegralType, which it extends) ---
  if (EnumerationType::Ptr::dynamicCast(type)) return QStringLiteral("e");

  // --- Array ---
  {
    ArrayType::Ptr arr = ArrayType::Ptr::dynamicCast(type);
    if (arr) {
      AbstractType::Ptr elem = arr->elementType();
      if (!elem) return QStringLiteral("a");

      // char[] → sz  (string buffer)
      IntegralType::Ptr integElem = IntegralType::Ptr::dynamicCast(elem);
      if (integElem && integElem->dataType() == IntegralType::TypeChar)
        return QStringLiteral("sz");

      // array of enum
      if (EnumerationType::Ptr::dynamicCast(elem)) return QStringLiteral("ae");

      // array of struct/union
      if (StructureType::Ptr::dynamicCast(elem))
        return isUnion ? QStringLiteral("aun") : QStringLiteral("ast");

      // array of int/float/double/bool
      IntegralType::Ptr integEl = IntegralType::Ptr::dynamicCast(elem);
      if (integEl) {
        QString tp = baseTypePrefixFromIntegral(integEl);
        if (!tp.isEmpty()) return QStringLiteral("a") + tp;
      }

      return QStringLiteral("a");
    }
  }

  // --- Pointer ---
  {
    PointerType::Ptr ptr = PointerType::Ptr::dynamicCast(type);
    if (ptr) {
      AbstractType::Ptr base = ptr->baseType();
      if (!base) return QStringLiteral("p");

      // Pointer to function → pfn
      if (FunctionType::Ptr::dynamicCast(base)) return QStringLiteral("pfn");

      // Pointer to char → psz
      IntegralType::Ptr integBase = IntegralType::Ptr::dynamicCast(base);
      if (integBase && integBase->dataType() == IntegralType::TypeChar)
        return QStringLiteral("psz");

      // Pointer to struct/union
      StructureType::Ptr structBase = StructureType::Ptr::dynamicCast(base);
      if (structBase) {
        // FILE is a typedef/struct — use pf
        if (structBase->qualifiedIdentifier().toString() == QLatin1String("FILE"))
          return QStringLiteral("pf");
        return isUnion ? QStringLiteral("pun") : QStringLiteral("pst");
      }

      return QStringLiteral("p");
    }
  }

  // --- Structure ---
  if (StructureType::Ptr::dynamicCast(type))
    return isUnion ? QStringLiteral("un") : QStringLiteral("st");

  // --- Integral ---
  {
    IntegralType::Ptr integral = IntegralType::Ptr::dynamicCast(type);
    if (integral) return baseTypePrefixFromIntegral(integral);
  }

  return QString();
}

// ---------------------------------------------------------------------------

static QString buildSuggestion(const QString& expectedFull,
                                const QString& name,
                                const PrefixInfo& extracted) {
  // Strip the detected prefix components from name to get the name body
  QString body = name;
  if (extracted.isGlobal) body = body.mid(1);                       // strip 'g'
  if (extracted.isConst)  body = body.mid(1);                       // strip 'k'
  if (!extracted.typeCompound.isEmpty())
    body = body.mid(extracted.typeCompound.length());

  if (!body.isEmpty() && body[0].isLower()) body[0] = body[0].toUpper();
  return expectedFull + body;
}

// ---------------------------------------------------------------------------

bool HungarianValidator::validate(const QString& name,
                                   const AbstractType::Ptr& type,
                                   bool isGlobal,
                                   bool isConst,
                                   bool isUnion,
                                   HungarianViolation* violation) const {
  if (name.isEmpty()) return true;
  if (name.startsWith(QLatin1Char('_'))) return true;

  // Skip all-uppercase identifiers (macro constants, enum values, type names)
  bool allUpper = true;
  for (const QChar& c : name) {
    if (c.isLetter() && c.isLower()) { allUpper = false; break; }
  }
  if (allUpper) return true;

  QString expectedType = prefixForType(type, isUnion);
  if (expectedType.isEmpty()) return true;  // unknown type, skip silently

  // Build the full expected prefix: [g][k]typeCompound
  QString expectedFull;
  if (isGlobal) expectedFull += QLatin1Char('g');
  if (isConst)  expectedFull += QLatin1Char('k');
  expectedFull += expectedType;

  PrefixInfo extracted = extractPrefix(name);

  // Build the full detected prefix
  QString detectedFull;
  if (extracted.isGlobal) detectedFull += QLatin1Char('g');
  if (extracted.isConst)  detectedFull += QLatin1Char('k');
  detectedFull += extracted.typeCompound;

  // For TypeLong, accept both 'i' and 'l'
  bool typeOk = (extracted.typeCompound == expectedType);
  if (!typeOk && expectedType == QLatin1String("l") &&
      extracted.typeCompound == QLatin1String("i")) {
    typeOk = true;  // 'i' is accepted as an alias for long
  }

  bool scopeOk = (extracted.isGlobal == isGlobal);
  bool constOk = (extracted.isConst  == isConst);

  if (scopeOk && constOk && typeOk) return true;

  if (violation) {
    violation->varName        = name;
    violation->actualType     = type ? type->toString() : QStringLiteral("?");
    violation->detectedPrefix = detectedFull;
    violation->expectedPrefix = expectedFull;
    violation->suggestion     = buildSuggestion(expectedFull, name, extracted);
  }

  return false;
}

// ---------------------------------------------------------------------------

bool HungarianValidator::validateFunction(const QString& name,
                                           const AbstractType::Ptr& retType,
                                           bool retIsUnion,
                                           HungarianViolation* violation) const {
  if (name.isEmpty()) return true;
  if (name.startsWith(QLatin1Char('_'))) return true;

  bool allUpper = true;
  for (const QChar& c : name) {
    if (c.isLetter() && c.isLower()) { allUpper = false; break; }
  }
  if (allUpper) return true;

  QString expectedType = prefixForType(retType, retIsUnion);
  if (expectedType.isEmpty()) return true;

  PrefixInfo extracted = extractPrefix(name);
  // Functions do not carry g/k modifiers in this convention
  bool typeOk = (extracted.typeCompound == expectedType);
  if (!typeOk && expectedType == QLatin1String("l") &&
      extracted.typeCompound == QLatin1String("i")) {
    typeOk = true;
  }

  if (!extracted.isGlobal && !extracted.isConst && typeOk) return true;

  if (violation) {
    violation->varName        = name;
    violation->actualType     = retType ? retType->toString() : QStringLiteral("?");
    violation->detectedPrefix = extracted.typeCompound;
    violation->expectedPrefix = expectedType;
    violation->suggestion     = buildSuggestion(expectedType, name, extracted);
  }

  return false;
}
