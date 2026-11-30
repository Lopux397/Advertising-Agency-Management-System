#pragma once

#include "../headers/collection.h"
#include "../headers/date.h"
#include "../headers/project.h"
#include "../headers/specialist.h"

#include <QWidget>

#include <optional>

namespace ProjectDialogHelpers
{
ServicePtr cloneService(const Service& service);
ServicePtr showServiceDialog(QWidget* parent,
                             const Collection<Specialist>& specialists,
                             const Service* existingService = nullptr);
std::optional<Date> askForActualEndDate(QWidget* parent,
                                        const std::optional<Date>& currentDate,
                                        const Date& minimumDate);
} // namespace ProjectDialogHelpers
