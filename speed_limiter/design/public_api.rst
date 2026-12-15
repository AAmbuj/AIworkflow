Public API
==========

The ``speed_limiter`` SEooC exposes one interface, ``speed_limiter::IOverspeedWarningFunction``
(header ``speed_limiter/speed_monitor/overspeed_warning_function.h``), implemented by
``speed_limiter::SpeedMonitor``. ``Step()`` is called once per 10 ms cycle
(``SpeedLimiter.AOU_CyclicInvocation``).

.. uml:: public_api.puml
   :align: center
   :alt: speed_limiter public API
