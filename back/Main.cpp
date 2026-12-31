
#include<iostream>
#include<thread>
#include<functional>
#include<stdexcept>




#include"SQLiteCpp.h"
#include"DataAccess.hpp"
#include"httplib.hpp"



#include"entity_parse.hpp"
#include"activity_service.hpp"
#include"date_utils.hpp"



namespace http = httplib;


//if the return is reference, then the object returned must not be a local object to the called function or else it will be destroyed upon function call end due to unwinding












// int main(int argc, char const *argv[]) {
//     /* code */
//     std::cout << "hello world" << "\n";
//     try {
//         // Open a database file
//         SQLite::Database    db("example.db3", SQLite::OPEN_READWRITE);//had to be in the same path as the source file and not the binary
        
//         //std::vector<std::string> cols; 
//         // SQLite::Statement stm (db, "select name from pragma_table_info('test')"); 
        
//         // while(stm.executeStep()) {
//         //     std::cout << "column: " << stm.getColumn("name").getString() << "\n";
//         // }
//         SQLite::Statement create(db, "create table if not exists activity_themes (id integer primary key, theme text)");
//         std::cout << ((create.exec() == 0) ? "table creation failed or already exists" : "created") << "\n";

//         DataAccess<DBTheme> theme_repo;
//         //DBTheme theme(1, "Green Economy");
//         //std::cout << "still running\n";

//         //std::cout << theme_repo.save(theme, db) ? "inserted\n" : "insertion failed\n";
        
        




//     } catch (std::exception &e) {
//         std::cout << e.what();
//         return 1;
//     }

//     //     SQLite::Statement create(db, "Create table if not exists test (id integer primary key, value text, size integer)");
//     //     int code = create.exec();
//     //     std::cout << "code: " << code << "\n";
//     //     SQLite::Statement insert(db, "insert into test (id, value, size) values (?, ?, ?)");
//     //     std::string s = "Hello world :)";
//     //     insert.bind(1,1);
//     //     insert.bind(2, s.c_str());
//     //     insert.bind(3,(uint32_t) s.size());
//     //     std::cout << insert.exec() << "\n";
//     //     // Compile a SQL query, containing one parameter (index 1)
//     //     SQLite::Statement query(db, "SELECT * FROM test WHERE size > ?");

//     //     // Bind the integer value 6 to the first parameter of the SQL query
//     //     query.bind(1, 6);

//     //     // Loop to execute the query step by step, to get rows of result
//     //     while (query.executeStep()) {
//     //         // Demonstrate how to get some typed column value
//     //         int         id      = query.getColumn(0);
//     //         const char* value   = query.getColumn(1);
//     //         size_t         size    = (size_t)(query.getColumn(2).getInt());

//     //         std::cout << "row: " << id << ", " << value << ", " << size << std::endl;
//     //     }
//     // }
//     // catch (std::exception& e) {
        
//     //     std::cout << "exception: " << e.what() << std::endl;
//     //     return 1;
//     // }

//     // httplib::Server server;
    
//     // server.Get("/test", [] (const httplib::Request &req, httplib::Response &resp) {
//     //     std::cout << "request received, contents: " << req.body << "\n";
//     //     req.
//     //     resp.status = 200;
//     //     resp.body = "Hello world from server!"; 
//     // });
    

//     // server.listen("127.0.0.1", 8080);


//     return 0;
// }

int fnc() {
    int i;
    return i;
}

int main(int argc, char const *argv[])
{

    http::Server server;
    server.Post("/item", [] (const http::Request &request, http::Response &response) {
        try {
        std::cout << request.body << "\n";
        std::cout << parse_activity_type(request.body).type;
        parse_activity(request.body);
        std::cout << "\n";
        response.status = http::StatusCode::Created_201;
        response.body = "Hello World";//move by default
        } catch(std::exception& e) {
            std::cout << e.what() << "\n";
            response.status = http::StatusCode::InternalServerError_500;
            response.body = "execution failed";
        }
    });

    server.Post("/activity", [](const http::Request &request, http::Response& response) {
       try {
            std::cout << request.body << "\n";
            json j = json::parse(request.body);
            Activity activity;
            j.get_to(activity);
            //std::cout << activity.id << " | " << activity.description << "\n";
            std::cout << activity.to_string();
            days d(11);
            activity.scheduled_for += d;
            response.status = http::Created_201;
            json resp = activity;
            std::ostringstream oss;
            oss << resp;
            
            response.body = j.dump();
            std::cout << "response sent\n";
        } catch(std::exception &er) {
            std::cout << er.what() << "\n";
        }
    });

    server.Get("/phone", [] (const http::Request &request, http::Response &response) {
        std::cout << "request from phone\n";

        response.status = http::StatusCode::OK_200;
        response.body = "Hello Phone from PC!";
    });

    //std::string date = "2026-12-30";
    auto tp = std::chrono::system_clock::now();
    std::string s = date_utils::tp_to_string(tp); 
    std::cout << s << "\n";
    tp = date_utils::parse_tp(s);
    days d(5);
    tp += d;
    std::cout << date_utils::tp_to_string(tp) << "\n";
    

    std::cout << "server running\n";
    server.listen("10.5.20.13", 80);
    std::cout << "server running";
    return 0;
}

/*
-Make sure PC gets the same IP address so that links don't become useless
-Listening on the wifi address means people can send data to me, careful with security
-also there is a problem related to the number of people that can be connected to the wifi to be on the same network    
*/