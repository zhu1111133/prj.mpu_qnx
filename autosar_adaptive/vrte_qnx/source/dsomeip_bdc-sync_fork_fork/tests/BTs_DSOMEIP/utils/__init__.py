import pytest

pytest.register_assert_rewrite("utils")
pytest.register_assert_rewrite("serv_sock_utils")
pytest.register_assert_rewrite("sockets")
pytest.register_assert_rewrite("cpu_load_utils")