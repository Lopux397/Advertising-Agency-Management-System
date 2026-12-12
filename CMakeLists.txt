cmake_minimum_required(VERSION 3.16)
project(Advertising-Agency-Management-System LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOUIC_SEARCH_PATHS "${CMAKE_CURRENT_SOURCE_DIR}/forms")

option(BUILD_DESKTOP_APP "Build the Qt desktop application" ON)
option(BUILD_PROJECT_INTELLIGENCE_TESTS
    "Build the optional Project Intelligence tests" OFF
)

if(BUILD_DESKTOP_APP)
    find_package(Qt6 REQUIRED COMPONENTS Core Widgets Network)

add_executable(Advertising-Agency-Management-System WIN32
    # Точка входа и главное окно
    sources/main.cpp
    sources/mainwindow.cpp
    sources/mainwindowConnections.cpp
    sources/mainwindowClients.cpp
    sources/mainwindowSpecialists.cpp
    sources/mainwindowCampaigns.cpp
    sources/mainwindowProjects.cpp
    sources/mainwindowManagement.cpp
    sources/mainwindowProjectDialog.cpp
    sources/projectDialogHelpers.cpp

    # Классы предметной области и файловая подсистема
    sources/client.cpp
    sources/specialist.cpp
    sources/budget.cpp
    sources/advertisingCampaign.cpp
    sources/date.cpp
    sources/service.cpp
    sources/designService.cpp
    sources/copywritingService.cpp
    sources/promotionService.cpp
    sources/project.cpp
    sources/projectReadinessChecker.cpp
    sources/projectIntelligenceEngine.cpp
    sources/projectIntelligenceService.cpp
    sources/fileManager.cpp
    sources/logger.cpp
    sources/agencySystem.cpp

    # Менеджеры предметной области
    sources/clientManager.cpp
    sources/specialistManager.cpp
    sources/campaignManager.cpp
    sources/projectManager.cpp

    # Пользователи и авторизация
    sources/user.cpp
    sources/userSession.cpp
    sources/passwordHasher.cpp
    sources/authManager.cpp
    sources/authorizationManager.cpp
    sources/userManager.cpp

    # Задачи, комментарии и учёт времени
    sources/task.cpp
    sources/taskManager.cpp
    sources/taskComment.cpp
    sources/taskCommentManager.cpp
    sources/timeEntry.cpp
    sources/timeEntryManager.cpp

    # Клиенты, расходы, уведомления и аудит
    sources/clientInteraction.cpp
    sources/clientInteractionManager.cpp
    sources/campaignExpense.cpp
    sources/campaignExpenseManager.cpp
    sources/notification.cpp
    sources/notificationManager.cpp
    sources/auditManager.cpp

    # Аналитика и экспорт
    sources/workloadService.cpp
    sources/reportService.cpp
    sources/csvExporter.cpp

    # Формы Qt Designer
    forms/mainwindow.ui
    forms/addClientDialog.ui
    forms/addSpecialistDialog.ui
    forms/addCampaignDialog.ui
    forms/addProjectDialog.ui
    forms/addServiceDialog.ui
    forms/addCampaignExpenseDialog.ui

    # Заголовочные файлы
    headers/advertisingCampaign.h
    headers/agencySystem.h
    headers/auditEvent.h
    headers/auditManager.h
    headers/authManager.h
    headers/authorizationManager.h
    headers/budget.h
    headers/campaignExpense.h
    headers/campaignExpenseManager.h
    headers/campaignManager.h
    headers/client.h
    headers/clientInteraction.h
    headers/clientInteractionManager.h
    headers/clientManager.h
    headers/collection.h
    headers/collectionUtils.h
    headers/copywritingService.h
    headers/csvExporter.h
    headers/date.h
    headers/designService.h
    headers/fileManager.h
    headers/localTime.h
    headers/logger.h
    headers/mainwindow.h
    headers/mainwindowManagementController.h
    headers/mainwindowUtils.h
    headers/notification.h
    headers/notificationManager.h
    headers/passwordHasher.h
    headers/project.h
    headers/projectDialogHelpers.h
    headers/projectManager.h
    headers/projectPaths.h
    headers/projectReadinessChecker.h
    headers/projectIntelligenceEngine.h
    headers/projectIntelligenceService.h
    headers/promotionService.h
    headers/reportService.h
    headers/role.h
    headers/service.h
    headers/specialist.h
    headers/specialistManager.h
    headers/task.h
    headers/taskComment.h
    headers/taskCommentManager.h
    headers/taskManager.h
    headers/textFieldCodec.h
    headers/timeEntry.h
    headers/timeEntryManager.h
    headers/user.h
    headers/userManager.h
    headers/userSession.h
    headers/validationUtils.h
    headers/workloadService.h

    # Заголовочные файлы исключений
    exceptions/auditLogException.h
    exceptions/authenticationException.h
    exceptions/authorizationException.h
    exceptions/dateTimeException.h
    exceptions/duplicateEntityException.h
    exceptions/entityNotFoundException.h
    exceptions/fileOperationException.h
    exceptions/inputFormatException.h
    exceptions/invalidComplexityException.h
    exceptions/outOfRangeException.h
    exceptions/validationException.h
)

target_include_directories(Advertising-Agency-Management-System PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/headers"
    "${CMAKE_CURRENT_SOURCE_DIR}/exceptions"
)

target_link_libraries(Advertising-Agency-Management-System PRIVATE
    Qt6::Core
    Qt6::Widgets
    Qt6::Network
)

endif() # BUILD_DESKTOP_APP

if(BUILD_PROJECT_INTELLIGENCE_TESTS)
    set(PROJECT_INTELLIGENCE_TEST_FILES
        tests/projectIntelligenceTests.cpp
        tests/projectIntelligenceServiceTests.cpp
        tests/qt_stubs/QDateTime
    )

    foreach(TEST_FILE IN LISTS PROJECT_INTELLIGENCE_TEST_FILES)
        if(NOT EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/${TEST_FILE}")
            message(FATAL_ERROR
                "Project Intelligence tests were enabled, but '${TEST_FILE}' was not found. "
                "Restore the tests directory or set BUILD_PROJECT_INTELLIGENCE_TESTS=OFF."
            )
        endif()
    endforeach()

    include(CTest)

    if(BUILD_TESTING)
        add_executable(project_intelligence_tests
            tests/projectIntelligenceTests.cpp
            sources/projectIntelligenceEngine.cpp
            headers/projectIntelligenceEngine.h
        )

        set_target_properties(project_intelligence_tests PROPERTIES
            AUTOMOC OFF
            AUTOUIC OFF
        )

        target_compile_options(project_intelligence_tests PRIVATE
            $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall -Wextra -Wpedantic -Wconversion -Wshadow>
        )

        add_test(NAME project_intelligence_tests COMMAND project_intelligence_tests)

        # Exercise the adapter against the real domain objects without requiring Qt.
        # A tiny QDateTime stub is used only to compile Project's LocalTime dependency;
        # no LocalTime behavior is invoked by these tests.
        add_executable(project_intelligence_service_tests
            tests/projectIntelligenceServiceTests.cpp
            tests/qt_stubs/QDateTime
            sources/projectIntelligenceEngine.cpp
            sources/projectIntelligenceService.cpp
            sources/projectReadinessChecker.cpp
            sources/project.cpp
            sources/date.cpp
            sources/service.cpp
            sources/designService.cpp
            sources/copywritingService.cpp
            sources/promotionService.cpp
            sources/specialist.cpp
            sources/user.cpp
            sources/task.cpp
            sources/timeEntry.cpp
            sources/advertisingCampaign.cpp
            sources/budget.cpp
        )

        set_target_properties(project_intelligence_service_tests PROPERTIES
            AUTOMOC OFF
            AUTOUIC OFF
        )

        target_include_directories(project_intelligence_service_tests BEFORE PRIVATE
            "${CMAKE_CURRENT_SOURCE_DIR}/tests/qt_stubs"
            "${CMAKE_CURRENT_SOURCE_DIR}/headers"
            "${CMAKE_CURRENT_SOURCE_DIR}/exceptions"
        )

        target_compile_options(project_intelligence_service_tests PRIVATE
            $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall -Wextra -Wpedantic -Wconversion -Wshadow>
        )

        add_test(NAME project_intelligence_service_tests COMMAND project_intelligence_service_tests)
    endif() # BUILD_TESTING
endif() # BUILD_PROJECT_INTELLIGENCE_TESTS
