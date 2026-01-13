/**
 * @file kdevhungarianvalidator.h
 *
 * @brief Hungarian Notation Check
 *
 * @author Gustavo Bacagine <gustavo.bacagine@protonmail.com>
 *
 * @date Jan 2026
 */

#ifndef _HUNGARIAN_VALIDATION_H_
#define _HUNGARIAN_VALIDATION_H_

#include <QString>
#include <QRegularExpression>
#include <QMap>

/**
 * @class HungarianValidator
 * @brief Hungarian Notation Validator
 */
class HungarianValidator {
public:

  /// @brief Empty contructor
  HungarianValidator();

  /**
   * @brief Check if the notation is valid
   *
   * @param name variable name
   * @param expectedType expected data type
   *
   * @return true Is valid notation
   * @return false Is invalid notation
   */
  bool isValid(const QString& name, QString* expectedType) const;

private:

  /**
   * @var prefixes
   * @brief Hungarian Notation prefixes list
   */
  QMap<QString, QString> prefixes;
};

#endif

