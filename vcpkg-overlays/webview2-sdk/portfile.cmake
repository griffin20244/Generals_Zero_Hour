vcpkg_download_distfile(ARCHIVE
    URLS "https://www.nuget.org/api/v2/package/Microsoft.Web.WebView2/${VERSION}"
    FILENAME "microsoft.web.webview2.${VERSION}.zip"
    SHA512 eb2faf9a00433ffd5879266242df494528f7c397df7622ffbaefd2c08437852832bea727446ba784ebf01861b958eac3a75e741ba30ff098d11bc02d5b9159e7
)

vcpkg_extract_source_archive(
    SOURCE_PATH
    ARCHIVE "${ARCHIVE}"
    SOURCE_BASE "${VERSION}"
    NO_REMOVE_ONE_LEVEL
)

file(COPY
    "${SOURCE_PATH}/build/native/include/"
    DESTINATION "${CURRENT_PACKAGES_DIR}/include"
)

# Link the loader statically so the game does not need to deploy a second,
# architecture-specific WebView2Loader.dll. The Evergreen WebView2 Runtime
# remains a machine prerequisite.
file(COPY
    "${SOURCE_PATH}/build/native/x64/WebView2LoaderStatic.lib"
    DESTINATION "${CURRENT_PACKAGES_DIR}/lib"
)

file(COPY
    "${CMAKE_CURRENT_LIST_DIR}/unofficial-webview2-config.cmake"
    DESTINATION "${CURRENT_PACKAGES_DIR}/share/unofficial-webview2"
)
file(MAKE_DIRECTORY "${CURRENT_PACKAGES_DIR}/share/${PORT}")
configure_file("${SOURCE_PATH}/LICENSE.txt"
    "${CURRENT_PACKAGES_DIR}/share/${PORT}/copyright"
    COPYONLY
)
