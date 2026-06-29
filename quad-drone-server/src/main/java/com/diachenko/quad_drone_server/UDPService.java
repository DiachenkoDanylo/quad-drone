package com.diachenko.quad_drone_server;

import org.springframework.stereotype.Service;
import java.net.DatagramPacket;
import java.net.DatagramSocket;
import java.net.InetAddress;
import java.net.SocketException;


@Service
public class UDPService {

    private final String ESP_IP = "192.168.0.100";
    private final int PORT = 3333;
    private DatagramSocket socket;

    public UDPService() throws SocketException {
        socket = new DatagramSocket();
    }

    public void send(String data) throws Exception {
        System.out.println("UDP " + data);
        byte[] buf = data.getBytes();

        DatagramPacket packet = new DatagramPacket(
                buf,
                buf.length,
                InetAddress.getByName(ESP_IP),
                PORT
        );
        socket.send(packet);
    }
}

