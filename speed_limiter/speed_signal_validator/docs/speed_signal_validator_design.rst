SpeedSignalValidator Unit Design
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

.. uml:: speed_signal_validator_class_diagram.puml
   :align: center
   :alt: SpeedSignalValidator class diagram

Complexity
----------

- Runtime: O(1) per ``Validate()`` call.
- Space: O(1); ``sizeof(SpeedSignalValidator)`` is 4 bytes (one ``SpeedKph`` and one ``bool``).

Memory Allocation
-----------------

No dynamic memory allocation. All state is held by value inside the object.

Thread Safety
-------------

Not thread-safe. A single instance shall only be used from one thread
(``SpeedLimiter.AOU_CyclicInvocation``). Distinct instances can be used concurrently.
