include("/home/fpaizs/Documents/UAS DASPRO/GUI-SISTEM-INVENTARIS-MADURA/_-B/.qt/QtDeploySupport.cmake")
include("${CMAKE_CURRENT_LIST_DIR}/inventaris-plugins.cmake" OPTIONAL)
set(__QT_DEPLOY_I18N_CATALOGS "qtbase")

qt6_deploy_runtime_dependencies(
    EXECUTABLE "/home/fpaizs/Documents/UAS DASPRO/GUI-SISTEM-INVENTARIS-MADURA/_-B/inventaris"
    GENERATE_QT_CONF
)
