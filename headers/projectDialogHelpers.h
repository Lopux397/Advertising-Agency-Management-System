#pragma once

#include "collection.h"
#include "date.h"
#include "project.h"
#include "specialist.h"

#include <QWidget>

#include <functional>
#include <optional>

class AgencySystem;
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
                             const Collection<Specialist>& specialists,
                             const Service* existingService = nullptr);
std::optional<Date> askForActualEndDate(QWidget* parent,
                                        const std::optional<Date>& currentDate,
                                        const Date& minimumDate);

void refreshProjectServiceTable(QTableWidget* table,
                                QLabel* totalCostLabel,
                                const ServiceList& services,
                                const AgencySystem& agency);
void connectProjectServiceActions(QDialog* dialog,
                                  Ui::AddProjectDialog& form,
                                  ServiceList& workingServices,
                                  const Collection<Specialist>& specialists,
                                  std::function<void()> refreshServiceTable);
} // пространство имён ProjectDialogHelpers
