file(GLOB SOURCES "*.cpp")

add_executable(MyProject)

target_sources(MyProject
PRIVATE
${SOURCES}
)
