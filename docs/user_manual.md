# TT_Planner User Manual

## Introduction

TT_Planner is a comprehensive tool for scheduling table tennis matches in federations. This manual guides you through using the application effectively.

## Getting Started

### Installation

See the main README.md for installation instructions.

### First Run

1. Launch TT_Planner
2. The main window will appear
3. Use the menu to access different features

## Main Features

### Data Input

#### Importing Club and Team Data

1. Go to File > Import > Club Data
2. Select CSV or JSON format
3. Choose your data file
4. Review and confirm the import

#### Supported Data Formats

**CSV Format:**
```csv
club_id,club_name,team_id,team_name,division
1,Club A,1,Team 1A,Division 1
1,Club A,2,Team 2A,Division 2
```

**JSON Format:**
```json
{
  "clubs": [
    {
      "id": 1,
      "name": "Club A",
      "teams": [
        {"id": 1, "name": "Team 1A", "division": "Division 1"}
      ]
    }
  ]
}
```

### Rule Definition

#### Using the Node-Based Editor

1. Open the Rule Editor from Tools > Rule Editor
2. Drag nodes from the palette
3. Connect nodes to define relationships
4. Save your rule configuration

#### Common Rule Types

- **Time Preferences**: Specify preferred match times
- **Venue Constraints**: Define home/away requirements
- **Blackout Dates**: Exclude certain dates
- **Inter-Club Rules**: Define relationships between clubs

### Schedule Generation

1. Select a division from the Division menu
2. Click Generate Schedule
3. Wait for the algorithm to complete
4. Review the generated schedule

### Schedule Visualization

#### Calendar View

- Monthly calendar showing all matches
- Color-coded by division
- Click matches for details

#### Timeline View

- Horizontal timeline of the season
- Team-specific views available
- Export options

## Advanced Features

### Optimization

TT_Planner uses advanced algorithms to:
- Minimize scheduling conflicts
- Maximize preference satisfaction
- Balance match distribution

### Export Options

- **CSV**: For spreadsheet applications
- **JSON**: For other tools
- **iCal**: For calendar applications
- **PDF**: Printable schedules

## Troubleshooting

### Common Issues

**Application won't start:**
- Check that all dependencies are installed
- Verify SDL2 libraries are available

**Import fails:**
- Check file format matches expected structure
- Verify file permissions

**Schedule generation slow:**
- Reduce number of constraints
- Check system resources

### Getting Help

- Check this manual
- Review the FAQ
- Create an issue on the project repository

## Best Practices

1. **Data Quality**: Ensure accurate club and team data
2. **Rule Simplicity**: Start with basic rules, add complexity gradually
3. **Regular Backups**: Save your configurations regularly
4. **Test Schedules**: Review generated schedules before publishing

## Keyboard Shortcuts

- `Ctrl+O`: Open file
- `Ctrl+S`: Save
- `Ctrl+G`: Generate schedule
- `F1`: Help
- `Esc`: Close dialog

---

*For technical support, please refer to the development team.*