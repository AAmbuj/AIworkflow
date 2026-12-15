WarningManager Unit Design
^^^^^^^^^^^^^^^^^^^^^^^^^^

.. uml:: warning_manager_class_diagram.puml
   :align: center
   :alt: WarningManager class diagram

Priority of outputs: ``kSystemUnavailable`` (safe state) > ``kOverspeedWarning`` > ``kOff``.
``kSystemUnavailable`` is latched until ``kRecoveryCycles`` consecutive valid signal cycles.

Complexity
----------

- Runtime: O(1) per ``Update()`` call.
- Space: O(1); ``sizeof(WarningManager)`` is 2 bytes.

Memory Allocation
-----------------

No dynamic memory allocation.

Thread Safety
-------------

Not thread-safe. A single instance shall only be used from one thread
(``SpeedLimiter.AOU_CyclicInvocation``). Distinct instances can be used concurrently.
