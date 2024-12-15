# **SDLE Second Assignment**
**Group T08G11**

---

## **Group Members**

1. **Bernardo Pinto** (up202108842@up.pt)
2. **Francisco Sousa** (up202108838@up.pt)
3. **Pedro Marcelino** (up202108754@up.pt)

---

## **How to run the project**


### **ZeroMQ Configuration**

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

### **Building the project**

To build the project, navigate to the src code, and create a build dir, if it does not exist
```bash
cd src
mkdir -p build
cd build
   ```

Then, build the project by doing
```bash
cmake ..
make
   ```

### **Running the project**

To run the project, open 3 windows in the console, and go to the build folder, than run the following

- 1st window: ´
```bash 
./broker
   ```
- 2nd window:  
```bash
./server {number of nodes/workers you want}
   ```
- 3rd window: 
```bash
./client
   ```

In the client window, you will see a friendly UI so that you can update your cart to the server, add items, remove items, obtain other carts, etc.

Also, you can add more workers by writing on the window of the server:
```bash
add
   ```
and then write the number of nodes you want
```bash
{number of nodes}
   ```
### **Simulating a broken connection**

If you want to simulate a broken connection, in the second window, instead of writing 
```bash
./server {number of nodes/workers you want}
   ```

Write:
```bash
./server {number of nodes/workers you want} {a number between 0 and (the number of nodes - 1)}
   ```

This way, the system simulates a broken node, at index argv[2] of the node list, which will froze the alive replies for 40 seconds, meaning that the broker won't choose this node for requests.
