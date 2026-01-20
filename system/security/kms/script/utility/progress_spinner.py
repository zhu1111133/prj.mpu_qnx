import threading
import time
import sys
from contextlib import contextmanager

class ProgressSpinner:
    """A thread-safe progress spinner for long-running operations."""
    
    def __init__(self, message="Processing", spinner_chars=None):
        self.message = message
        self.spinner_chars = spinner_chars or ['|', '/', '-', '\\']
        self._stop_event = threading.Event()
        self._thread = None
        self._is_running = False
        
    def _spin(self):
        """Internal method to handle the spinning animation."""
        idx = 0
        while not self._stop_event.is_set():
            char = self.spinner_chars[idx % len(self.spinner_chars)]
            sys.stdout.write(f'\r{char} {self.message}...')
            sys.stdout.flush()
            idx += 1
            time.sleep(0.2)
        
        # Clear the line when done
        sys.stdout.write('\r' + ' ' * (len(self.message) + 10) + '\r')
        sys.stdout.flush()
    
    def start(self):
        """Start the spinner in a separate thread."""
        if not self._is_running:
            self._stop_event.clear()
            self._thread = threading.Thread(target=self._spin, daemon=True)
            self._thread.start()
            self._is_running = True
    
    def stop(self):
        """Stop the spinner and clean up."""
        if self._is_running:
            self._stop_event.set()
            if self._thread and self._thread.is_alive():
                self._thread.join(timeout=1)
            self._is_running = False
    
    def update_message(self, new_message):
        """Update the spinner message while it's running."""
        self.message = new_message
    
    @contextmanager
    def spin(self):
        """Context manager for automatic start/stop."""
        self.start()
        try:
            yield self
        finally:
            self.stop()

# Convenience function for single-line usage
def with_spinner(message="Processing", spinner_chars=None):
    """Decorator or context manager for adding spinner to functions."""
    def decorator(func):
        def wrapper(*args, **kwargs):
            spinner = ProgressSpinner(message, spinner_chars)
            with spinner.spin():
                return func(*args, **kwargs)
        return wrapper
    
    # If used as context manager
    if callable(message):
        func = message
        message = "Processing"
        return decorator(func)
    
    return ProgressSpinner(message, spinner_chars).spin()
