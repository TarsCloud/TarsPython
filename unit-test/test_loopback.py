"""Run generated bindings against an isolated server from the installed wheel."""
from pathlib import Path
import os
import socket
import subprocess
import sys
import tempfile
import threading
import time
import unittest

EXAMPLE = Path(__file__).resolve().parents[1] / "example/HelloServer"
sys.path.insert(0, str(EXAMPLE))
from Test.Hello import Hello, HelloProxy, HelloPrxCallback, TestReq
from tars.kernel import Application


class Calculator(Hello):
    def initialize(self):
        pass

    def destroy(self):
        pass

    def add(self, a, b, current):
        return a + b

    def test(self, req, rsp, current):
        rsp.c = req.a + req.b
        return 0


servant = Calculator()


class Server(Application):
    def initialize(self):
        self.addServant(servant, "Test.HelloServer.HelloObj")

    def destroyApp(self):
        pass


class Reply(HelloPrxCallback):
    def __init__(self):
        super().__init__()
        self.done = threading.Event()
        self.result = None

    def callback_test(self, ret, rsp):
        self.result = (ret, rsp.c)
        self.done.set()

    def callback_test_exception(self, code):
        self.result = code
        self.done.set()


class RpcTest(unittest.TestCase):
    def test_unanswered_call_times_out(self):
        # A live listener that never responds distinguishes a deadline from refusal.
        with socket.socket() as listener:
            listener.bind(("127.0.0.1", 0))
            listener.listen(1)
            port = listener.getsockname()[1]
            proxy = HelloProxy(f"Test.HelloServer.HelloObj@tcp -h 127.0.0.1 -p {port} -t 3000")
            proxy.prx.tars_timeout(300)
            with self.assertRaisesRegex(RuntimeError, "invoke timeout"):
                proxy.add(1, 2)

    def test_sync_and_async(self):
        self.exercise([sys.executable, str(Path(__file__).resolve())])

    @unittest.skipUnless(os.environ.get("TARS_CPP_PEER"), "build peer.cpp for C++ interop")
    def test_cpp_server(self):
        self.exercise([os.environ["TARS_CPP_PEER"]])

    def exercise(self, command):
        with tempfile.TemporaryDirectory() as work, socket.socket() as rpc, socket.socket() as admin:
            rpc.bind(("127.0.0.1", 0))
            admin.bind(("127.0.0.1", 0))
            port = rpc.getsockname()[1]
            lines = (EXAMPLE / "Test.HelloServer.config.conf").read_text().splitlines()
            config = "\n".join(line for line in lines if not line.strip().startswith(
                ("node=", "locator=", "stat=", "property=")))
            config = config.replace("16009", str(admin.getsockname()[1]))
            path = Path(work) / "server.conf"
            path.write_text(config.replace("0.0.0.0 -p 11111", f"127.0.0.1 -p {port}") + "\n")
            rpc.close()
            admin.close()
            server = subprocess.Popen(command + [f"--config={path}"], cwd=work)
            try:
                deadline = time.monotonic() + 15
                while True:
                    self.assertIsNone(server.poll(), "server exited during startup")
                    try:
                        with socket.create_connection(("127.0.0.1", port), timeout=0.5):
                            break
                    except OSError:
                        if time.monotonic() >= deadline:
                            raise
                        time.sleep(0.05)
                endpoint = f"Test.HelloServer.HelloObj@tcp -h 127.0.0.1 -p {port} -t 3000"
                peer = os.environ.get("TARS_CPP_PEER")
                if peer and command[0] != peer:
                    subprocess.run([peer, "client", endpoint], cwd=work, timeout=15, check=True)
                proxy = HelloProxy(endpoint)
                self.assertEqual(proxy.add(-42, 42), 0)
                req = TestReq()
                req.a, req.b = 123, -30
                ret, rsp = proxy.test(req)
                self.assertEqual((ret, rsp.c), (0, 93))
                callback = Reply()
                req.b = 10
                proxy.async_test(callback, req)
                self.assertTrue(callback.done.wait(5))
                self.assertEqual(callback.result, (0, 133))
            finally:
                server.terminate()
                try:
                    server.wait(5)
                except subprocess.TimeoutExpired:
                    server.kill()
                    server.wait()


if __name__ == "__main__":
    app = Server()
    app.main(sys.argv)
    app.waitForShutdown()
