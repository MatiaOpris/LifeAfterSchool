# Life After School

A C++ / Qt Widgets event management desktop application built with a layered OOP architecture, polymorphic Undo/Redo, Qt Model-View (`QAbstractTableModel` + `QStyledItemDelegate`), file persistence, and custom `QPainter` analytics.

## Features

- **Layered Architecture**
  - **Domain (`domain/`)**: `Event` entity with stream serialization, regex-based `EventValidator`, and custom exception hierarchy (`RepositoryException`, `ValidationException`, `FileException`).
  - **Repository (`repository/`)**: `EventRepository` persisted to `repository.txt`, and `UserRepository` with polymorphic `FileHandler` (`CSVFileHandler`, `HTMLFileHandler`) for exporting and opening `userEvents.csv` / `userEvents.html`.
  - **Service (`service/`)**: `Services` coordinating validation, live search/filtering, monthly sorting, and separate Admin & User undo/redo stacks.
  - **Unit Tests (`tests/`)**: Automated test suite (`Tests::runAll()`) executed at startup before `QApplication::exec()`.

- **Admin Mode**
  - Add, update, and delete events with validation and duplicate checks.
  - Live search/filter by type, description, or date.
  - Multi-step **Undo / Redo** (`Ctrl+Z` / `Ctrl+Y`) implemented polymorphically via `ActionUndo` (`UndoAdd`, `UndoRemove`, `UndoUpdate`).

- **User Mode & Model-View**
  - One-by-one monthly event browser (`Next Event`, `Participate`, `Open Event Link`).
  - Personal schedule management with multi-step **Undo / Redo** (`UndoUserAdd`, `UndoUserRemove`).
  - **Table View Window** (`QTableView` + `UserEventsModel` inheriting from `QAbstractTableModel`) with a custom `LinkButtonDelegate` (`QStyledItemDelegate`) rendering an interactive **Open Link** button in the Link column.

- **Analytics Chart**
  - Custom `QPainter` bar chart (`ChartWindow`) displaying event distribution by category.

## Branch Structure

- **`main`** — Shared backend (`domain/`, `repository/`, `service/`, `tests/`) and Model-View components (`UserEventsModel`, `LinkButtonDelegate`).
- **`without-qt-designer`** — Pure C++ Qt Widgets UI built manually in code (no `.ui` files).
- **`with-qt-designer`** — Qt Designer `.ui` forms with `CMAKE_AUTOUIC ON` and obsidian/warm-cream styling.

## Build & Run

### Prerequisites
- C++17 compiler
- CMake 3.16+
- Qt 6 or Qt 5 (`Widgets`, `Gui`)

### macOS (Homebrew)
```bash
brew install cmake qt

git clone https://github.com/MatiaOpris/LifeAfterSchool.git
cd LifeAfterSchool

# Choose a UI branch:
git checkout with-qt-designer      # or: git checkout without-qt-designer

cmake -B build -DCMAKE_PREFIX_PATH="$(brew --prefix qt)"
cmake --build build
./build/LifeAfterSchool
```
