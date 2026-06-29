package com.diachenko.quad_drone_server;

import java.io.FileWriter;
import java.io.IOException;
import java.time.*;
import java.time.format.DateTimeFormatter;
import org.springframework.stereotype.Service; 


@Service
public class FileWriterService {

   private FileWriter myWrite;

   DateTimeFormatter fmtFile = DateTimeFormatter.ofPattern("yyyy_dd_HH-mm");
   DateTimeFormatter fmtLog = DateTimeFormatter.ofPattern("HH-mm-ss");

    public void init()throws IOException {
        LocalDateTime ldt = LocalDateTime.now();
        myWrite = new FileWriter(ldt.format(fmtFile));
    }

    public FileWriterService() throws IOException{
        init();
    
    }

    void writeLog(String tag, String value){
        try{
            myWrite.write(tag + " : " + value + " - " + LocalDateTime.now().format(fmtLog) + "\n"); 
        } catch (IOException e) {
           e.printStackTrace();
        } 
   
    }


}
