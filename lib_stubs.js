mergeInto(LibraryManager.library, {
  pthread_getaffinity_np: function() { return -1; },
  pthread_setaffinity_np: function() { return -1; },
  sched_getcpu: function() { return 0; }
});
