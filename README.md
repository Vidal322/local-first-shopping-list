# **SDLE Second Assignment**
**Group T08G11**

---

## **Group Members**

1. **Bernardo Pinto** (up202108842@up.pt)
2. **Francisco Sousa** (up202108838@up.pt)
3. **Pedro Marcelino** (up202108754@up.pt)

---

## **Project Requirements**

### **Crow 1.2.0**

To set up **Crow 1.2.0**, follow these steps:

1. Download **Crow 1.2.0** from the official [Crow GitHub releases page](https://github.com/CrowCpp/Crow/releases/tag/v1.2.0).

2. Extract the downloaded ZIP file.

3. Copy the necessary directories to system paths:

```bash
   sudo cp -r include /usr/local/include
   sudo cp -r lib /usr/local/lib

```

### **Install ASIO (Dependency)**

Install the required `asio` library using the following command:

```bash
sudo apt-get install libasio-dev

```
## **ZeroMQ Configuration**

To configure ZeroMQ for the project, follow these steps:

1. **Check if ZeroMQ is Installed**

   Verify the installation of the ZeroMQ library on your system using the following command:
   ```bash
   sudo apt-get install libzmq3-dev
   ```
   ```bash
    ldconfig -p | grep zmq
    ```

2. Update CMakeLists.txt with ZeroMQ Path

In your CMakeLists.txt file, ensure the path to the libzmq.so library is correct.
set(ZeroMQ_LIBRARY /path/to/libzmq.so)
