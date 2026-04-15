#include<iostream>
#include<string>
#include<list>
#include<map>
#include<set>
#include "md5.h"

//一致性hash环的取值范围
using uint = unsigned int;
class PhysicalHost;
class VirtualHost;

//虚拟节点
class VirtualHost
{
public:
	VirtualHost(std::string ip, PhysicalHost* p)
		:ip_(ip), physicalhost_(p)
	{
		md5_ = md5_32(ip);
	}
public:
	//需要运算符重载
	bool operator<(const VirtualHost& host) const
	{
		return md5_ < host.md5_;
	}
	bool operator==(const VirtualHost& host) const
	{
		return ip_ == host.ip_;
	}
	uint getMd5() const
	{
		return md5_;
	}
	PhysicalHost* getPhysicalHost() const
	{
		return physicalhost_;
	}
private:
	std::string ip_;	//虚拟节点的IP
	uint md5_;	 //在一致性hash环上映射的位置
	PhysicalHost* physicalhost_;	  //虚拟节点隶属的物理节点
};

//物理节点
class PhysicalHost
{
public:
	PhysicalHost(std::string ip, int virtualNum)
		:ip_(ip)
	{
		//初始化虚拟节点
		for (int i = 0; i < virtualNum; i++)
		{
			virtualhost_.emplace_back(ip + "-VNode-" + std::to_string(i), this);
		}
	}
	std::string getIp() const
	{
		return ip_;
	}
	const std::list<VirtualHost>& getVirtualHost() const
	{
		return virtualhost_;
	}
private:
	std::string ip_;	//物理机器的IP
	std::list<VirtualHost> virtualhost_;	//存储虚拟节点列表
};

//一致性hash环
class ConsistentHash
{
public:
	//添加物理主机的虚拟节点到hash环上
	void addPhysicalHost(PhysicalHost& host)
	{
		auto list = host.getVirtualHost();
		for (auto& vhost : list)
		{
			//set容器插入是需要排序，重载"<"
			hashCircle_.insert(vhost);
		}
	}
	//删除物理主机的虚拟节点
	void deletePhysicalHost(PhysicalHost& host)
	{
		auto list = host.getVirtualHost();
		for (auto& vhost : list)
		{
			auto it = hashCircle_.find(vhost);		//重载"=="
			if (it != hashCircle_.end())
			{
				hashCircle_.erase(vhost);
			}
		}
	}
	//根据客户端IP获取物理主机的IP
	std::string getHost(std::string clientIp) const
	{
		uint md5 = md5_32(clientIp);
		for (auto host : hashCircle_)
		{
			//找到md5在hash环上沿顺时针遇到的第一个虚拟节点
			if (host.getMd5() > md5)
			{
				return host.getPhysicalHost()->getIp();
			}
		}
		//到环尾重新回到环首
		return hashCircle_.begin()->getPhysicalHost()->getIp();
	}
private:
	std::set<VirtualHost> hashCircle_;
};

void showConsistentHash(const ConsistentHash& consistenthash)
{
	//客户端IP
	std::list<std::string>iplist{
		"192.168.1.12",
		"192.168.1.14",
		"192.168.1.23",
		"192.168.1.45",
		"192.168.1.35",
		"192.168.1.46",
		"192.168.1.67",
		"192.168.1.64",
		"192.168.1.75",
		"192.168.1.134",
		"192.168.1.85"
	};

	//把客户端IP和其对应的物理IP都存到map容器中
	std::map<std::string, std::list<std::string>> logmap;
	for (auto clientIp : iplist)
	{
		std::string host = consistenthash.getHost(clientIp);	//获取客户端IP对应的物理IP
		logmap[host].emplace_back(clientIp);
	}
	for (auto pair : logmap)
	{
		std::cout << "物理主机：" << pair.first << std::endl;
		std::cout << "客户端映射的数量：" << pair.second.size() << std::endl;
		for (auto ip : pair.second)
		{
			std::cout << ip << std::endl;
		}
	}
	std::cout << "--------------------------" << std::endl;
}

int main()
{
	/*auto hash = md5("shdv");
	std::cout << hash << std::endl;*/

	//实例并初始化物理IP
	PhysicalHost host1("10.115.124.10", 150);
	PhysicalHost host2("10.115.124.20", 150);
	PhysicalHost host3("10.115.124.30", 150);

	ConsistentHash consistenthash;
	consistenthash.addPhysicalHost(host1);
	consistenthash.addPhysicalHost(host2);
	consistenthash.addPhysicalHost(host3);

	showConsistentHash(consistenthash);

	consistenthash.deletePhysicalHost(host1);

	showConsistentHash(consistenthash);

	return 0;
}