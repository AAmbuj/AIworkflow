OverspeedDetector Unit Design
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

.. uml:: overspeed_detector_class_diagram.puml
   :align: center
   :alt: OverspeedDetector class diagram

State machine: ``kNormal`` → ``kOverspeed`` after ``kDebounceCycles`` consecutive cycles with
``speed > limit + kActivationOffsetKph``; ``kOverspeed`` → ``kNormal`` as soon as
``speed <= limit + kDeactivationOffsetKph``. Thresholds are computed in ``uint32_t`` so that
no limit value can wrap around.

Complexity
----------

- Runtime: O(1) per ``Evaluate()`` / ``Reset()`` call.
- Space: O(1); ``sizeof(OverspeedDetector)`` is 2 bytes.

Memory Allocation
-----------------

No dynamic memory allocation.

Thread Safety
-------------

Not thread-safe. A single instance shall only be used from one thread
(``SpeedLimiter.AOU_CyclicInvocation``). Distinct instances can be used concurrently.
