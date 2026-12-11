#pragma once

#include "collection.h"
#include "date.h"
#include "project.h"

#include <QWidget>

#include <functional>
#include <optional>

class QDialog;
class QLabel;
class QTableWidget;

namespace Ui
{
class AddProjectDialog;
}

namespace ProjectDialogHelpers
{
ServicePtr cloneService(const Service& service);
ServicePtr showServiceDialog(QWidget* parent,
                             const Service* existingService = nullptr);
std::optional<Date> askForActualEndDate(QWidget* parent,
                                        const std::optional<Date>& currentDate,
                                        const Date& minimumDate);

void refreshProjectServiceTable(QTableWidget* table,
                                QLabel* totalCostLabel,
                                const ServiceList& services);
void connectProjectServiceActions(QDialog* dialog,
                                  Ui::AddProjectDialog& form,
                                  ServiceList& workingServices,
                                  std::function<void()> refreshServiceTable);
} // пространство имён ProjectDialogHelpers
