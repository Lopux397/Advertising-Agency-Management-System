cmake_minimum_required(VERSION 3.19)
project(Advertising-Agency-Management-System LANGUAGES CXX)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Widgets)

qt_standard_project_setup()

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

qt_add_executable(Advertising-Agency-Management-System
    WIN32 MACOSX_BUNDLE
    sources/main.cpp

    # Главное окно Qt и контроллеры страниц
    sources/mainwindow.cpp
    sources/mainwindowConnections.cpp
    sources/mainwindowDashboard.cpp
    sources/mainwindowClients.cpp
    sources/mainwindowSpecialists.cpp
    sources/mainwindowCampaigns.cpp
    sources/mainwindowProjects.cpp
    sources/mainwindowProjectDialog.cpp
    sources/projectDialogHelpers.cpp
    headers/mainwindowUtils.h
    headers/projectDialogHelpers.h
    headers/mainwindow.h

    # Модели предметной области и бизнес-логика
    forms/mainwindow.ui
    headers/client.h
    sources/client.cpp
    headers/specialist.h
    sources/specialist.cpp
    headers/budget.h
    sources/budget.cpp
    headers/advertisingCampaign.h
    sources/advertisingCampaign.cpp
    headers/date.h
    sources/date.cpp
    headers/service.h
    sources/service.cpp
    headers/designService.h
    sources/designService.cpp
    headers/copywritingService.h
    sources/copywritingService.cpp
    headers/promotionService.h
    sources/promotionService.cpp
    headers/project.h
    sources/project.cpp
    headers/collection.h
    headers/collectionUtils.h
    headers/projectReadinessChecker.h
    sources/projectReadinessChecker.cpp
    headers/fileManager.h
    headers/textFieldCodec.h
    headers/validationUtils.h
    sources/fileManager.cpp
    exceptions/entityNotFoundException.h
    exceptions/duplicateEntityException.h
    exceptions/validationException.h
    exceptions/invalidComplexityException.h
    exceptions/fileOperationException.h
    exceptions/outOfRangeException.h
    exceptions/dateTimeException.h
    headers/logger.h
    sources/logger.cpp
    sources/fileManagerClients.cpp
    sources/fileManagerSpecialists.cpp
    sources/fileManagerCampaigns.cpp
    # Сохранение и загрузка данных
    sources/fileManagerProjects.cpp
    headers/agencySystem.h
    headers/projectPaths.h
    sources/agencySystem.cpp
    headers/clientManager.h
    headers/specialistManager.h
    headers/campaignManager.h
    headers/projectManager.h
    sources/clientManager.cpp
    sources/specialistManager.cpp
    sources/campaignManager.cpp
    sources/projectManager.cpp
    # Диалоговые окна Qt Designer
    forms/addClientDialog.ui
    forms/addSpecialistDialog.ui
    forms/addCampaignDialog.ui
    forms/addProjectDialog.ui
    forms/addServiceDialog.ui
    forms/addCampaignExpenseDialog.ui
)

set_target_properties(Advertising-Agency-Management-System PROPERTIES
    AUTOUIC_SEARCH_PATHS "${CMAKE_CURRENT_SOURCE_DIR}/forms"
)

target_link_libraries(Advertising-Agency-Management-System
    PRIVATE
        Qt::Core
        Qt::Widgets
)

target_compile_definitions(Advertising-Agency-Management-System PRIVATE
    QT_NEEDS_QMAIN
)

install(TARGETS Advertising-Agency-Management-System
    BUNDLE  DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

qt_generate_deploy_app_script(
    TARGET Advertising-Agency-Management-System
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)
install(SCRIPT ${deploy_script})
