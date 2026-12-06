# Diagrams

| Folder | What it is |
|---|---|
| `png/` | Every figure as an image: UML Figures 1 to 18 and the ERD. These are the images in `docs/UML_Diagrams.pdf` and `docs/Database_Diagram.pdf`. |
| `src/` | The Python scripts that draw the figures. |

The finished documents are the PDFs in `docs/`. They were written in Word and use the images in `png/`.

## Changing a figure

The words for each figure are in `src/content.py`. The classes in each
figure are in `src/figs_*.py`. The ERD is read straight from the SQL files in
`database/`, so it updates itself when the schema changes.

To redraw you need Python 3 and Graphviz. Run these from `docs/diagrams`:

```
python3 src/figs_people.py build
python3 src/figs_data.py build
python3 src/figs_modules.py build
python3 src/figs_ui.py build
python3 src/figs_gui.py build
python3 src/usecase.py build
python3 src/fig_overview.py build
python3 src/erd.py ../../database build
```

Each script writes its figures to `build/`. Copy any figure you changed into
`png/` with the same file name, then update the picture in the Word document.
