SpeedMonitor Unit Design
^^^^^^^^^^^^^^^^^^^^^^^^

.. uml:: speed_monitor_class_diagram.puml
   :align: center
   :alt: SpeedMonitor class diagram

``SpeedMonitor`` implements the public ``IOverspeedWarningFunction`` interface and owns one
instance of each unit by value (composition). Each ``Step()`` runs validation → detection →
warning arbitration; detection is only evaluated for a valid signal with an active limit,
otherwise the detector is reset.

Complexity
----------

- Runtime: O(1) per call of any member function.
- Space: O(1); ``sizeof(SpeedMonitor)`` is at most 24 bytes (vtable pointer plus unit states).

Memory Allocation
-----------------

No dynamic memory allocation. The object can be placed in static storage.

Thread Safety
-------------

Not thread-safe. A single instance shall only be used from one thread
(``SpeedLimiter.AOU_CyclicInvocation``). Distinct instances can be used concurrently.
