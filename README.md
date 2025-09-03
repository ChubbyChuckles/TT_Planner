# TT_Planner

## Table Tennis Federation Match Scheduler

A sophisticated tool written in C to automate the planning of table tennis federation match schedules. This application handles complex scheduling requirements for multiple clubs, teams, and divisions, incorporating user preferences and constraints through an intuitive graphical interface.

## Features

- **Multi-level Scheduling**: Supports multiple clubs, each with multiple teams across various divisions
- **Two-Round Seasons**: Generates schedules where each team plays every other team in their division twice
- **Complex Constraint Handling**: Manages preferences like preferred weekdays/times, blackout dates, and inter-club rules
- **Node-Based Rule System**: Visual rule definition using a drag-and-drop interface
- **Interactive GUI**: Built with SDL2 for data input and schedule visualization
- **Optimal Scheduling**: Uses constraint satisfaction algorithms to generate conflict-free schedules
- **Data Import/Export**: Supports CSV and JSON formats for club/team data
- **Schedule Visualization**: Multiple views including calendar, timeline, and statistics

## Prerequisites

### Core Development Tools
- GCC compiler (version 9.0+)
- Make build system
- Git for version control

### GUI Libraries
- SDL2 development libraries
- SDL2_ttf for text rendering
- Dear ImGui for immediate mode GUI

### Data Processing Libraries
- cJSON library for JSON parsing
- libcsv for CSV file handling

### Testing Framework
- CUnit testing framework

## Installation

### Install Dependencies (Ubuntu/Debian)
```bash
sudo apt update
sudo apt install gcc make git
sudo apt install libsdl2-dev libsdl2-ttf-dev
sudo apt install libcunit1-dev
# Install cJSON (may need to build from source)
git clone https://github.com/DaveGamble/cJSON.git
cd cJSON && make && sudo make install
```

### Install Dependencies (macOS with Homebrew)
```bash
brew install gcc make git sdl2 sdl2_ttf cunit
# Install cJSON
brew install cjson
```

## Building

1. Clone the repository:
```bash
git clone <repository-url>
cd TT_Planner
```

2. Build the project:
```bash
make
```

3. (Optional) Run tests:
```bash
make test
```

## Usage

### Basic Usage
```bash
./build/tt_planner
```

### Command Line Options
- `--help`: Display help information
- `--config <file>`: Specify configuration file
- `--input <file>`: Load club/team data from file
- `--output <file>`: Export schedule to file

### GUI Workflow
1. **Data Import**: Import club and team information via CSV/JSON
2. **Rule Definition**: Use the node-based editor to define scheduling constraints
3. **Schedule Generation**: Run the optimization algorithm to create the schedule
4. **Visualization**: View the generated schedule in various formats
5. **Export**: Save the schedule for distribution

## Project Structure

```
TT_Planner/
├── src/                    # Source code
│   ├── main.c             # Application entry point
│   ├── data_input.c       # Data parsing and import
│   ├── scheduler.c        # Scheduling algorithms
│   ├── gui.c              # GUI implementation
│   └── utils.c            # Utility functions
├── include/               # Header files
│   ├── data_input.h
│   ├── scheduler.h
│   ├── gui.h
│   └── utils.h
├── tests/                 # Unit tests
├── docs/                  # Documentation
├── build/                 # Build artifacts
├── roadmaps/              # Implementation plans
└── README.md
```

## Configuration

The application can be configured through:
- Command line arguments
- Configuration files (JSON format)
- GUI settings panel

## Contributing

1. Fork the repository
2. Create a feature branch (`git checkout -b feature/amazing-feature`)
3. Commit your changes (`git commit -m 'Add amazing feature'`)
4. Push to the branch (`git push origin feature/amazing-feature`)
5. Open a Pull Request

## Testing

Run the test suite:
```bash
make test
```

## Documentation

Detailed documentation is available in the `docs/` directory:
- API Reference
- User Manual
- Development Guide

## License

This project is licensed under the MIT License - see the LICENSE file for details.

## Roadmap

See `roadmaps/implementation_plan.txt` for detailed development roadmap and current progress.

## Support

For support and questions:
- Create an issue on GitHub
- Check the documentation in `docs/`
- Review the implementation plan for feature status

## Acknowledgments

- SDL2 for GUI framework
- cJSON for JSON processing
- Constraint satisfaction algorithm implementations