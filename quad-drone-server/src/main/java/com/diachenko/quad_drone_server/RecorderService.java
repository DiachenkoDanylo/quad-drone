package com.diachenko.quad_drone_server;

import jakarta.annotation.PreDestroy;
import org.springframework.stereotype.Service;
import java.io.BufferedReader;
import java.io.InputStreamReader;
import org.springframework.boot.context.event.ApplicationReadyEvent;
import org.springframework.context.event.EventListener; 


@Service
public class RecorderService {

    private Process process;

    //@EventListener(ApplicationReadyEvent.class)
    public void start() throws Exception {

        String dateTime = java.time.LocalDateTime.now()
                .format(java.time.format.DateTimeFormatter.ofPattern("yyyy-MM-dd_HH-mm-ss"));
        ProcessBuilder pb = new ProcessBuilder(
                "ffmpeg",
        
                "-f", "mjpeg",
                "-framerate", "20",
        
                "-reconnect", "1",
                "-reconnect_streamed", "1",
                "-reconnect_delay_max", "2",
        
                "-i", "http://localhost:8080/video",
        
                "-c:v", "libx264",
                "-pix_fmt", "yuv420p",
        
                "-fps_mode", "cfr",
                "-r", "20",
        
                "record_" + dateTime + ".mp4"
        );
        pb.redirectErrorStream(true);

        process = pb.start();
        
        new Thread(() -> {
            try (BufferedReader br = new BufferedReader(
                    new InputStreamReader(process.getInputStream()))) {

                String line;
                while ((line = br.readLine()) != null) {
                    System.out.println("FFMPEG: " + line);
                }
            } catch (Exception e) {
                e.printStackTrace();
            }
        }).start();

        System.out.println("FFmpeg started AFTER Spring is ready");
    }


    //@PreDestroy
    public void shutdown() {
        if (process != null && process.isAlive()) {
            process.destroy();
            System.out.println("FFmpeg recording stopped");
        }
    }
}
