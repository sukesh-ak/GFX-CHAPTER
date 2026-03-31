#!/bin/bash
# Download Doxygen Awesome CSS theme files

echo "Setting up Doxygen Awesome CSS theme..."

# Create directory if it doesn't exist
mkdir -p css

# Download CSS files
echo "Downloading doxygen-awesome.css..."
curl -sL https://raw.githubusercontent.com/jothepro/doxygen-awesome-css/main/doxygen-awesome.css \
    -o css/doxygen-awesome.css

echo "Downloading doxygen-awesome-sidebar-only.css..."
curl -sL https://raw.githubusercontent.com/jothepro/doxygen-awesome-css/main/doxygen-awesome-sidebar-only.css \
    -o css/doxygen-awesome-sidebar-only.css

echo "✓ Doxygen Awesome CSS theme installed!"
echo ""
echo "Now run: cd .. && doxygen doxygen/Doxyfile"
