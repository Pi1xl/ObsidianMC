add_executable(ObsidianStandalone
        src/Main.cpp
)
target_link_libraries(ObsidianStandalone
    PRIVATE ObsidianClientLib ObsidianServerLib
)
