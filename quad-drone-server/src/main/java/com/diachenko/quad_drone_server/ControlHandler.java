package com.diachenko.quad_drone_server;

import org.springframework.stereotype.Component;
import org.springframework.web.socket.TextMessage;
import org.springframework.web.socket.WebSocketSession;
import org.springframework.web.socket.handler.TextWebSocketHandler;


@Component
public class ControlHandler extends TextWebSocketHandler {

    private final UDPService udpService;
    private final FileWriterService fileWriterService;

    public ControlHandler(UDPService udpService, FileWriterService fileWriterService) {
        this.udpService = udpService;
        this.fileWriterService = fileWriterService; 
    }

    @Override
    protected void handleTextMessage(WebSocketSession session, TextMessage message) throws Exception {
        System.out.println(message.getPayload().toString());
        String[] xy = message.getPayload().split(",");
        String payload = "CTRL:" + xy[0] + "," + xy[1] + "," + xy[2] + "," + xy[3] + "," + xy[4];  // "x,y"
        fileWriterService.writeLog("UDP", payload);
        udpService.send(payload);
    }
}

