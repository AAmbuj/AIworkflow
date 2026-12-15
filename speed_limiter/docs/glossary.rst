Glossary
========

.. glossary::

   integrity level
      ASIL rating (QM, A, B, C, D) indicating the level of safety rigor required.

   SEooC
      Safety Element out of Context: developed against assumed system requirements and
      assumptions of use instead of a concrete vehicle project.

   AoU
      Assumption of Use: obligation the integrator of the SEooC has to fulfill.

   cycle
      One call of ``IOverspeedWarningFunction::Step`` (nominally every 10 ms).

   activation threshold
      Active speed limit plus 3 km/h. Speeds above it count towards the overspeed debounce.

   deactivation threshold
      Active speed limit plus 1 km/h. Speeds at or below it clear an active overspeed warning.
