# Build script for Student Management System console application (Flat Directory Structure)

# Define source files explicitly
$sourceFiles = @(
    "Person.cpp",
    "Student.cpp",
    "Attendance.cpp",
    "Marks.cpp",
    "FeeManager.cpp",
    "Scholarship.cpp",
    "FileManager.cpp",
    "Authentication.cpp",
    "ReportGenerator.cpp",
    "StudentManager.cpp",
    "main.cpp"
)
$outputExe = "student_manager.exe"

Write-Host "Compiling Student Management System C++ source files from root folder..." -ForegroundColor Cyan

# Compile with C++17 support
g++ -std=c++17 $sourceFiles -o $outputExe

# Check status
if ($LASTEXITCODE -eq 0) {
    Write-Host "--------------------------------------------------------" -ForegroundColor Green
    Write-Host "SUCCESS: Compilation complete!" -ForegroundColor Green
    Write-Host "Executable generated: $outputExe" -ForegroundColor Green
    Write-Host "To run the application, type: .\$outputExe" -ForegroundColor Green
    Write-Host "--------------------------------------------------------" -ForegroundColor Green
} else {
    Write-Host "--------------------------------------------------------" -ForegroundColor Red
    Write-Host "ERROR: Compilation failed with exit code $LASTEXITCODE" -ForegroundColor Red
    Write-Host "Please check the compiler errors above." -ForegroundColor Red
    Write-Host "--------------------------------------------------------" -ForegroundColor Red
    exit $LASTEXITCODE
}
