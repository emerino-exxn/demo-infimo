# INFIMO cybersecurity proposal (document for CIRCE)

`infimo_eval_circe.tex` is the document for CIRCE, the
technology centre that evaluates and pre-certifies the cybersecurity of
INFIMO before its formal certification. It speaks of INFIMO, the range, whose
cybersecurity it describes; only the unit delivered to CIRCE is named an
INFIMO-I: its table, the material delivered, the bench and the lane of the unit
in the roadmap. In the evaluation, CIRCE plays every
role of the customer: the owner of the unit and the administrator of the
installation where it manages it; EXXN plays the manufacturer. The document is
in Spanish, for readers who know the cryptography:

- chapters 1 to 8: the solution, as the cybersecurity document for the customer
  describes it, with the authorization server in a chapter of its own, and, in
  chapter 8, each requirement of IEC 62443-4-2 with its status in the solution;
- chapters 9 to 11: what CIRCE does with the unit that it received without
  owner, step by step, P1 to P13, with the management application and the tools of the owner, from its
  keys to the service, the one-off update of its delivered firmware (P5,
  `tools/infimoadmin/update_unit.py`, which is not part of the solution), the collector of
  the audit log included, and its decommissioning and release at the end;
- chapter 12: the expected security behavior of the solution, property by
  property, and where it is recorded, as the specification that the evaluation
  checks. Attacking the solution is the work of the evaluators: the document
  gives them neither attack tools nor attacks to try;
- appendix A: the messages of the tools, their cause and what to do.

It has two editions, built from the same sources (see "The two editions"):
the full one, above, and the edition of the solution, which leaves out
everything that serves to put the unit in service or test it.

It is derived from the cybersecurity document for the customer
(`docs/customer/cybersecurity`), from the Technical Reference Manual
(`docs/trm`, chapters 24, 25 and 27 to 33) and from the tools that it documents:
`tools/infimoadmin`, `tools/infimocollect`, `tools/authserver` and
`tools/wireshark`. When any of them changes what it describes, update this
document too. At the end of chapter 1, the table "Características principales"
summarizes what the solution does, and the table "Límites de la solución" its
parameters and declared limitations, each row with its section: a change of
any of them changes its row too. The steps in the management application follow its specification
(TRM, chapter "Management application"), without the names of its screens; the steps of the owner
and P5 use the tools.

Chapter 8 gives each base requirement of IEC 62443-4-2 a status, with the
mechanism that covers it and its section. "Previsto" means planned in the
security roadmap of the TRM (chapter 33), and "Fuera de alcance", declared out
of scope in section 2.4: a change of the solution, of the roadmap or of the
scope changes its rows, and the figure `iec62443.tex`, which repeats each
status and counts them.

## Template

The preamble is a copy of that of the cybersecurity document for the customer,
everything before `\begin{document}`, which is itself the preamble of the TRM
with the differences that its README lists. Only these differ from it:

- the PDF title and the title of the running header;
- the version data of the delivery;
- the package `multirow`, for the label of a group of rows in its own column,
  as in the table of the traffic;
- after the additions of that document, those of this one: `\paso`, a step of
  the procedure; the boxes `comprobacion` and `nota`, in the style of those of
  the TRM; `\porcompletar`, a datum that EXXN fills in before the delivery;
  the labels of the protection of a traffic, in the colors of the figures
  (`\protclear`, `\protsigned`, `\protsealed`, `\prottls`), and its two ends,
  with the pictograms of the figures (`\extremos`); `\comandocod`, the
  opcode of an operation and the code of its command under its name, as in the
  table of the commands; `\conicono`, a table cell
  with a pictogram before its text, as in the table of the keys; and straight
  quotes in the listings (`upquote`), since CIRCE copies the commands as they
  are; and, next to `\partlytag` and `\plannedtag`, the other statuses of a
  requirement of IEC 62443-4-2: `\coveredtag`, `\nottag` and `\outtag`.

When that preamble changes, copy it again and keep these differences.

The figure `handshake.tex` is the TRM figure `session_handshake.tex` in Spanish.
The figures `alta.tex` and `baja.tex` are copies of those of
the cybersecurity document for the customer, with CIRCE as the owner,
"instalación" for "subestación", and, in `alta.tex`, the key that opens the
sealed state named as in chapter 5: when those change, change their copies.
`sistema.tex`, `credenciales.tex` and `trama.tex` started as copies and are now
this document's own: the first drawn with pictograms, some defined in the
figure; the second as the chain of trust, a row per signed document; and the
third with the size of each field, in the section of the management protocol,
which explains the frames of the figures before chapter 4 shows them. `estados.tex`,
`auditoria.tex`, `hoja_ruta.tex`, `banco.tex`, `servidor.tex` and `iec62443.tex` are this
document's own too.

## The two editions

| Edition | Root file | PDF | Content |
|---|---|---|---|
| Full | `infimo_eval_circe.tex` | `build/infimo_eval_circe.pdf` | Everything |
| Solution | `infimo_circe_solucion.tex` | `build/infimo_circe_solucion.pdf` | The summary and chapters 1 to 8, without the section "Unidad entregada" |

The edition of the solution is the one for CIRCE while the architecture is
preliminary (since 2026-11-06: the authorization server becomes central, and
its emergency mechanism is still to be agreed with the customer and CIRCE).
It describes the solution and leaves out the unit delivered, the procedure
(chapters 9 to 11), the expected behavior (chapter 12) and appendix A, so
that CIRCE does not start testing an architecture that may change. Those
parts stay in the sources and in the full edition, which keeps receiving
every change of the common chapters. The common chapters are the same in both
editions: the edition of the solution leaves out whole parts, and never
trims or rewrites the text of the others.

`infimo_circe_solucion.tex` only defines `\sinprocedimiento` and reads
`infimo_eval_circe.tex`, whose preamble then sets `\ifprocedimiento` to false.
The list of chapters leaves out the procedure, the expected behavior and the
appendix under `\ifprocedimiento`. Inside the common chapters, `\ifprocedimiento
... \fi` only wraps whole blocks of the full edition, with no `\else`: a paragraph
and its enumeration in the summary, a paragraph and its list in the
introduction, and the section "Unidad entregada". The text around them is the
same in both editions. Only the cover and the revision history, which identify
the edition, have a text for each.

A reference from a common chapter to a part that the edition of the solution
leaves out (a step `\pasoref`, or a label of chapters 9 to 12 or of the
appendix) needs its own `\ifprocedimiento`: build both editions after every
change, and check that the log of each has no undefined reference.

## Before a delivery

The draft marks, `\pending` and `\porcompletar`, must be gone; in the full
edition, the versions of the management application, of the tools, of the firmware package and of the bundle of the
server, and the test CID. The exception is the `\pending` of chapter 6 on the
emergency mechanism of the authorization server: it goes to CIRCE on purpose,
until that mechanism is agreed.

The table "Unidad entregada" has the data of the unit delivered, from the
factory run and its `ownership` after the release: serial number, MAC address,
firmware, fingerprint of the device key and last sequence numbers. The example
numbers of chapter 4 (its sections "Mecanismos de la propiedad", with the table
of the sequence numbers, and "El alta, la baja y la liberación, paso a paso"),
of P5, P9, P11 and section "Fin de la evaluación", and of the figures `alta.tex`, `baja.tex` and
`hoja_ruta.tex` follow from the last number of the owner: another unit may need
others.

## Layout

- `infimo_eval_circe.tex`: preamble, title page, revision
  history and the list of chapters; the full edition.
- `infimo_circe_solucion.tex`: the edition of the solution, from the same
  sources.
- `chapters/`: one chapter per file, in reading order; the appendices use
  letter prefixes.
- `figures/`: TikZ figures, with the styles of the TRM.
- `delivery/`: the files of the delivery that come from no tool: the test CID,
  `CIRCE-EVAL.CID`, which `scripts/circe_delivery.ps1` copies to the folder of
  the management computer.
- `build/`: build products, not versioned.

## Build

From this folder, with MiKTeX or TeX Live, as the TRM, one edition at a time:

    latexmk -pdf -outdir=build infimo_eval_circe.tex
    latexmk -pdf -outdir=build infimo_circe_solucion.tex

or three passes of `pdflatex -output-directory=build` on the root file. Each
edition has its own auxiliary files, named after its root file.

A viewer that locks the PDF, such as Adobe Acrobat Reader, makes pdflatex stop
with `I can't write on file`. latexmk then keeps reporting that error, without
running pdflatex, until a source changes: once the viewer has closed the PDF,
force the build with `latexmk -g`.

## Deliveries

Each delivery to CIRCE updates `\docversion` and `\docdate` in the
preamble, adds a row to the revision history, in the text of the edition that
it sends, and is built from a committed state, which is recorded with the
delivery. The PDF sent is kept with the
project documentation, not in Git.
